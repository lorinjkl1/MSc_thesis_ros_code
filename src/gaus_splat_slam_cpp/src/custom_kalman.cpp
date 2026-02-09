
#include "gaus_splat_slam_cpp/custom_kalman.hpp"


CustomKalman::CustomKalman() :  filter(std::make_unique<ExtendedKalman<16, 6>>(init_x(),init_P(),init_Q(),0.0,&f,&f_diff,&normalize_state)) {
 }

Eigen::Matrix<double, 16, 1> CustomKalman::init_x(){
  //Eigen::VectorXd x_init = Eigen::VectorXd::Zero(16);
  Eigen::Matrix<double, 16, 1>  x_init = Eigen::Matrix<double, 16, 1>::Zero();
  x_init(3)=1.0; //set w of orientation quaternion to 1
  return x_init;
}

Eigen::Matrix<double, 16, 16> CustomKalman::init_P(){
  Eigen::Matrix<double, 16, 16> P_init = Eigen::Matrix<double, 16, 16>::Identity();// process uncertanty
  P_init.block<3,3>(0,0) *= 0.05; //position
  P_init.block<4,4>(3,3) *= 0.05; //orientation
  P_init.block<3,3>(7,7) *= 0.1; //velocity
  P_init.block<3,3>(10,10) *= 0.001; //accel bias
  P_init.block<3,3>(13,13) *= 0.001; //gyro bias
  return P_init;
}

Eigen::Matrix<double, 16, 16> CustomKalman::init_Q(){
  Eigen::Matrix<double, 16, 16> Q = Eigen::Matrix<double, 16, 16>::Identity();// meas uncertanty
  Q.block<3,3>(0,0)*= 1e-3; //position
  Q.block<4,4>(3,3) *= 1e-3; //orientation
  Q.block<3,3>(7,7) *= 1e-1; //velocity
  Q.block<3,3>(10,10) *= 1e-6; //accel bias
  Q.block<3,3>(13,13) *= 1e-6; //gyro bias
  return Q;
}

void CustomKalman::init(double init_time){
  filter->kalman_init(init_x(),init_P(),init_time);
}

Eigen::Matrix<double, 7, 1> CustomKalman::get_pose_estimate() const{
  auto x = filter->get_x();
  return x.segment<7>(0);
  //return x(Eigen::seq(0,6));
}

double CustomKalman::get_last_timestamp() const{
  return filter->get_last_timestamp();
}

void CustomKalman::imu_step(Eigen::Matrix<double, 6, 1> meas, double timestamp){
 
  Eigen::Matrix<double, 3, 3> grav_cov = Eigen::Matrix<double, 3, 3>::Identity();
  grav_cov *= (0.1 * 0.1);

  auto grav_dir = meas.segment<3>(0).normalized();
  auto u = meas;

  filter->kalman_step<3>(u,grav_dir,grav_cov,&h_gravity,&h_gravity_diff,timestamp);

}

void CustomKalman::map_step(Eigen::Matrix<double, 7, 1> meas, double timestamp){
  double map_position_std = 0.005;
  double map_orientation_std = 0.005;
  Eigen::Matrix<double, 7, 7> map_cov = Eigen::Matrix<double, 7, 7>::Identity();

  map_cov.block<3,3>(0,0) *= map_position_std*map_position_std; 
  map_cov.block<4,4>(3,3) *= map_orientation_std*map_orientation_std;

  filter->update_step<7>(meas,map_cov,&h_map,&h_map_diff); 
  
}

Eigen::Matrix<double, 16, 1> CustomKalman::f(Eigen::Matrix<double, 16, 1> x, Eigen::Matrix<double, 6, 1> u, double delta_time){
  const auto pos = x.segment<3>(0);
  const auto orient = Eigen::Quaterniond(x(3),x(4),x(5),x(6));
  const auto velo = x.segment<3>(7);
  const auto accel_bias = x.segment<3>(10);
  const auto gyro_bias = x.segment<3>(13);
  

  const auto accel_unbiased = u.segment<3>(0) - accel_bias;
  const auto gyro_unbiased = u.segment<3>(3) - gyro_bias;


  const auto delta_orient = omega_to_quat(gyro_unbiased, delta_time);
  auto orient_new = orient * delta_orient;


  const auto RotM = orient_new.toRotationMatrix();
  //const auto RotM = orient.toRotationMatrix();
  const auto a_world = (RotM * accel_unbiased) + g;

  const auto velo_new = velo*0.9 + a_world * delta_time;  // drag to compensate for too much drift..
  //const auto velo_new = velo + a_world * delta_time;

  const auto pos_new = pos + (velo * delta_time) + (0.5 * a_world * delta_time * delta_time);

  auto x_new = x;
  x_new.segment<3>(0) = pos_new;
  x_new(3) = orient_new.w(); //quaternion coeffs are wrong order.. we do w, x, y, z
  //x.segment<3>(4) = orient_new.coeffs().segment<3>(0);
  x_new.segment<3>(4) = orient_new.vec();
  x_new.segment<3>(7) = velo_new;
  //x_new.segment<3>(10) = accel_bias_new;
  //x_new.segment<3>(13) = gyro_bias_new;
  x_new.segment<3>(10) = accel_bias;
  x_new.segment<3>(13) = gyro_bias;

  auto d_orient = orient * orient_new.conjugate();

  return x_new;
}

Eigen::Matrix<double, 16, 16> CustomKalman::f_diff(Eigen::Matrix<double, 16, 1> x, Eigen::Matrix<double, 6, 1> u, double delta_time){
  const double eps_base = std::sqrt(std::numeric_limits<double>::epsilon()) *2.0;

  Eigen::Matrix<double, 16, 16> F = Eigen::Matrix<double, 16, 16>::Zero();
  for(uint32_t i=0;i<16;i++){
    double eps = eps_base * std::max(1.0, std::abs(x(i)));
    auto x_eps = x; 
    x_eps(i) = x_eps(i) - eps;
    auto f0 = f(x_eps,u,delta_time);
    x_eps(i) = x_eps(i) + 2.0*eps;
    auto f1 = f(x_eps,u,delta_time);

    F.col(i) = (f1 - f0)/ (2.0*eps);
  }
  return F;
}

Eigen::Matrix<double, 16, 16> CustomKalman::f_diff_ana(Eigen::Matrix<double, 16, 1> x, Eigen::Matrix<double, 6, 1> u, double delta_time){
  
  Eigen::Matrix<double, 16, 16> F = Eigen::Matrix<double, 16, 16>::Zero();

  // Extract state components
  //Eigen::Matrix<double, 3, 1> pos = x.segment<3>(0);
  Eigen::Quaterniond q(x(3), x(4), x(5), x(6));
  //Eigen::Matrix<double, 3, 1> vel = x.segment<3>(7);
  Eigen::Matrix<double, 3, 1> ba = x.segment<3>(10);  // accel bias
  Eigen::Matrix<double, 3, 1> bg = x.segment<3>(13);  // gyro bias
  
  // Extract measurements
  Eigen::Matrix<double, 3, 1> a_meas = u.segment<3>(0);
  Eigen::Matrix<double, 3, 1> w_meas = u.segment<3>(3);
  
  // Unbiased measurements
  Eigen::Matrix<double, 3, 1> a_unbiased = a_meas - ba;
  Eigen::Matrix<double, 3, 1> w_unbiased = w_meas - bg;
  
  // Rotation matrix
  Eigen::Matrix<double, 3, 3> R = q.toRotationMatrix();
  
  // World frame acceleration
  //Eigen::Matrix<double, 3, 1> a_world = R * a_unbiased + g;
  
  F.block<3, 3>(0, 0) = Eigen::Matrix<double, 3, 3>::Identity();  // d(pos_new)/d(pos)
  F.block<3, 3>(0, 7) = Eigen::Matrix<double, 3, 3>::Identity() * delta_time;  // d(pos_new)/d(vel)
  
   // d(pos_new)/d(q): comes from d(a_world)/d(q) = d(R*a_unbiased)/d(q)
  Eigen::Matrix<double, 3, 4> da_world_dq = dRv_dq(q, a_unbiased);
  F.block<3, 4>(0, 3) = 0.5 * da_world_dq * delta_time * delta_time;
  
  // d(pos_new)/d(ba): a_world depends on ba through a_unbiased
  F.block<3, 3>(0, 10) = -0.5 * R * delta_time * delta_time;  // d(pos_new)/d(ba)
  
  double theta = w_unbiased.norm() * delta_time;
  Eigen::Matrix<double, 3, 1> axis = (theta > 1e-9) ? w_unbiased.normalized() : Eigen::Matrix<double, 3, 1>(1, 0, 0);
  
  // Delta quaternion from angular velocity
  Eigen::Quaterniond dq;
  if (theta > 1e-9) {
    double half_theta = theta / 2.0;
    dq.w() = std::cos(half_theta);
    dq.vec() = std::sin(half_theta) * axis;
  } else {
    dq.w() = 1.0;
    dq.vec() = 0.5 * delta_time * w_unbiased;
    //dq.vec() << 0.0, 0.0, 0.0;
    printf("\n\n\n\n VERY SMALL ANGLE !!! \n\n\n\n");
  }
  
  // Jacobian of quaternion multiplication: d(q * dq)/dq
  Eigen::Matrix<double, 4, 4> Q_left;
  Q_left << dq.w(), -dq.x(), -dq.y(), -dq.z(),
            dq.x(),  dq.w(), -dq.z(),  dq.y(),
            dq.y(),  dq.z(),  dq.w(), -dq.x(),
            dq.z(), -dq.y(),  dq.x(),  dq.w();

  
  F.block<4, 4>(3, 3) = Q_left;  // d(q_new)/d(q)
  
  // d(q_new)/d(bg): derivative through w_unbiased
  Eigen::Matrix<double, 4, 3> dq_dbg = Eigen::Matrix<double, 4, 3>::Zero();
  
  

  // For the quaternion product q_new = q ⊗ dq:
  // d(q ⊗ dq)/d(dq) is given by the right-multiplication matrix of q
  Eigen::Matrix4d Q_right;
  Q_right << q.w(), -q.x(), -q.y(), -q.z(),
             q.x(),  q.w(),  q.z(), -q.y(),
             q.y(), -q.z(),  q.w(),  q.x(),
             q.z(),  q.y(), -q.x(),  q.w();
  

  Eigen::Matrix<double, 4, 3> ddq_dw = Eigen::Matrix<double, 4, 3>::Zero();
  if(theta > 1e-6) { 
    double half_theta = theta / 2.0;
    double s = std::sin(half_theta);
    double c = std::cos(half_theta);
    
    // Full derivative (not small angle approximation)
    ddq_dw.row(0) = -0.5 * delta_time * s / theta * axis.transpose();
    
    Eigen::Matrix<double, 3, 3> daxis_dw = (Eigen::Matrix<double, 3, 3>::Identity() - axis * axis.transpose()) / theta;
    ddq_dw.block<3, 3>(1, 0) = 0.5 * delta_time * (c / theta * axis * axis.transpose() + s / theta * daxis_dw);
}else{
  ddq_dw.row(0).setZero();  // d(dq.w)/d(w) ≈ 0 for small angles
  ddq_dw.block<3, 3>(1, 0) = 0.5 * delta_time * Eigen::Matrix<double, 3, 3>::Identity();
}

  auto dq_dbg = -Q_right * ddq_dw;  // negative because bg subtracts from w_meas
  F.block<4, 3>(3, 13) = dq_dbg;  // d(q_new)/d(bg)
  F.block<3, 3>(7, 7) = Eigen::Matrix<double, 3, 3>::Identity()* 0.9;  // d(vel_new)/d(vel)
  // d(vel_new)/d(q)
  F.block<3, 4>(7, 3) = da_world_dq * delta_time;
  // d(vel_new)/d(ba)
  F.block<3, 3>(7, 10) = -R * delta_time;
  F.block<3, 3>(10, 10) = Eigen::Matrix<double, 3, 3>::Identity();  // d(ba_new)/d(ba)
  F.block<3, 3>(13, 13) = Eigen::Matrix<double, 3, 3>::Identity();  // d(bg_new)/d(bg)

  return F;
}




Eigen::Matrix<double, 16, 1> CustomKalman::normalize_state(Eigen::Matrix<double, 16, 1> x){
  //x.segment<4>(3) = x.segment<4>(3).normalized();
  auto orient = Eigen::Quaterniond(x(3),x(4),x(5),x(6));
  orient.normalize();
  x(3)=orient.w();
  x.segment<3>(4) =orient.vec();
  return x;
}



Eigen::Matrix<double, 3, 1> CustomKalman::h_gravity(Eigen::Matrix<double, 16, 1> x){
  auto orient = Eigen::Quaterniond(x(3),x(4),x(5),x(6));
  auto accel_bias = x.segment<3>(10);

  auto rotM = orient.toRotationMatrix();
  auto a_pred = (-1 * (rotM.transpose() * g));// + accel_bias;

  auto a_pred_norm = a_pred.normalized();
  return a_pred_norm;
}

Eigen::Matrix<double, 3, 16> CustomKalman::h_gravity_diff_ana(Eigen::Matrix<double, 16, 1> x){


  Eigen::Matrix<double, 3, 16> H = Eigen::Matrix<double, 3, 16>::Zero();
  Eigen::Quaterniond orient(x(3), x(4), x(5), x(6));
  Eigen::Matrix<double, 3, 1> accel_bias = x.segment<3>(10);

  auto rotM = orient.toRotationMatrix();
  Eigen::Matrix<double, 3, 1> a_pred = rotM.transpose() * (-g) + accel_bias;


  auto a_pred_norm = a_pred.normalized();

  // Jacobian of normalization: d(v/||v||)/dv
  Eigen::Matrix<double, 3, 3> J_norm = (Eigen::Matrix<double, 3, 3>::Identity() - a_pred_norm * a_pred_norm.transpose()) / a_pred.norm();

  // d(a_pred)/d(q): derivative of R^T * neg_g

  Eigen::Quaterniond q_conj = orient.conjugate();
  Eigen::Matrix<double, 3, 4> dRTv_dq_temp = dRv_dq(q_conj, -g);
  
  Eigen::Matrix<double, 3, 4> da_pred_dq;
  da_pred_dq.col(0) = dRTv_dq_temp.col(0);   // dqw* = dqw
  da_pred_dq.col(1) = -dRTv_dq_temp.col(1);  // dqx* = -dqx
  da_pred_dq.col(2) = -dRTv_dq_temp.col(2);  // dqy* = -dqy  
  da_pred_dq.col(3) = -dRTv_dq_temp.col(3);  // dqz* = -dqz
  
  
  // Apply normalization Jacobian: d(normalized)/d(q) = J_norm * d(a_pred)/d(q)
  H.block<3, 4>(0, 3) = J_norm * da_pred_dq;
  
  // d(a_pred_norm)/d(ba)
  H.block<3, 3>(0, 10) = J_norm;

  return H;
}



inline Eigen::Matrix<double, 3, 4> CustomKalman::dRv_dq(const Eigen::Quaterniond& q, const Eigen::Matrix<double, 3, 1>& v) {
  double qw = q.w(), qx = q.x(), qy = q.y(), qz = q.z();
  double vx = v(0), vy = v(1), vz = v(2);
  
  Eigen::Matrix<double, 3, 4> J;
  

  J.col(0) << -2*qz*vy + 2*qy*vz,
               2*qz*vx - 2*qx*vz,
              -2*qy*vx + 2*qx*vy;
  
  J.col(1) << -4*qx*vx + 2*qy*vy + 2*qz*vz,
               2*qy*vx - 4*qx*vy - 2*qw*vz,
               2*qz*vx + 2*qw*vy - 4*qx*vz;
  
  J.col(2) << -4*qy*vx + 2*qx*vy + 2*qw*vz,
               2*qx*vx - 4*qy*vy + 2*qz*vz,
              -2*qw*vx + 2*qz*vy - 4*qy*vz;
  
  J.col(3) << -4*qz*vx - 2*qw*vy + 2*qx*vz,
               2*qw*vx - 4*qz*vy + 2*qy*vz,
               2*qx*vx + 2*qy*vy - 4*qz*vz;
  
  return J;
}



Eigen::Matrix<double, 3, 16> CustomKalman::h_gravity_diff(Eigen::Matrix<double, 16, 1> x){
  //const double eps = 1e-6;
  const double eps_base = std::sqrt(std::numeric_limits<double>::epsilon()) *2.0;
  Eigen::Matrix<double, 3, 16> H = Eigen::Matrix<double, 3, 16>::Zero();
  for(uint32_t i=0;i<16;i++){
    double eps = eps_base * std::max(1.0, std::abs(x(i)));
    auto x_eps = x; 
    x_eps(i) = x_eps(i) - eps;
    auto f0 = h_gravity(x_eps);
    x_eps(i) = x_eps(i) + 2.0*eps;
    auto f1 = h_gravity(x_eps);
    //H.block<3,1>(0,i) = (f1 - f0)/ (2.0*eps);
    H.col(i) = (f1 - f0)/ (2.0*eps);
  }
  return H;
}

Eigen::Matrix<double, 7, 1> CustomKalman::h_map(Eigen::Matrix<double, 16, 1> x){
  //auto pred = x(Eigen::seq(0,6));
  auto pred = x.segment<7>(0);

  return pred;
}

Eigen::Matrix<double, 7, 16> CustomKalman::h_map_diff(Eigen::Matrix<double, 16, 1> x){

  Eigen::Matrix<double, 7, 16> H = Eigen::Matrix<double, 7, 16>::Zero();
  H.block<7, 7>(0, 0) = Eigen::Matrix<double, 7, 7>::Identity();

  return H;
}

Eigen::Matrix<double, 7, 16> CustomKalman::h_map_diff_num(Eigen::Matrix<double, 16, 1> x){
  const double eps_base = std::sqrt(std::numeric_limits<double>::epsilon()) *2.0;
  Eigen::Matrix<double, 7, 16> H = Eigen::Matrix<double, 7, 16>::Zero();
  for(uint32_t i=0;i<16;i++){
    double eps = eps_base * std::max(1.0, std::abs(x(i)));
    auto x_eps = x;
    x_eps(i) = x_eps(i) - eps;
    auto f0 = h_map(x_eps);
    x_eps(i) = x_eps(i) + 2.0*eps;
    auto f1 = h_map(x_eps);
    H.block<7,1>(0,i) = (f1 - f0)/ (2.0*eps);
  }
  return H;
}


Eigen::Quaterniond CustomKalman::omega_to_quat(Eigen::Matrix<double, 3, 1> omega, double delta_time){
  auto angle = omega.norm() * delta_time;

  if(angle <= 1e-9){
    return Eigen::Quaterniond(1,0,0,0);
  }

  Eigen::Matrix<double, 3, 1> axis = omega.normalized();

  return Eigen::Quaterniond(
      std::cos(angle/2),
      axis.x() * std::sin(angle/2),
      axis.y() * std::sin(angle/2),
      axis.z() * std::sin(angle/2));

}


