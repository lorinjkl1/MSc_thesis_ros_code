#ifndef EXT_KALMAN_H
#define EXT_KALMAN_H

#include <cstdio>
#include <memory>
#include <Eigen/Core>
#include <Eigen/Dense>

#include "gaus_splat_slam_cpp/perf_debug_timer.hpp"


template< uint32_t x_size, uint32_t u_size >
class ExtendedKalman {

private:
  Eigen::Matrix<double, x_size, 1> x;
  Eigen::Matrix<double, x_size, x_size> P;
  Eigen::Matrix<double, x_size, x_size> Q;
  Eigen::Matrix<double, x_size, x_size> I;
  double last_timestamp;

  Eigen::Matrix<double, x_size, 1> (*f)(Eigen::Matrix<double, x_size, 1> x,Eigen::Matrix<double, u_size, 1> u,double delta_time);
  Eigen::Matrix<double, x_size, x_size>  (*f_diff) (Eigen::Matrix<double, x_size, 1> x,Eigen::Matrix<double, u_size, 1> u,double delta_time);
  Eigen::Matrix<double, x_size, 1> (*normalize_state)(Eigen::Matrix<double, x_size, 1> x);



public:
  ExtendedKalman(Eigen::Matrix<double, x_size, 1> x_init, 
                  Eigen::Matrix<double, x_size, x_size>  P_init,
                  Eigen::Matrix<double, x_size, x_size>  Q,
                  double init_time,
                  Eigen::Matrix<double, x_size, 1>  (*f)(Eigen::Matrix<double, x_size, 1>  x,Eigen::Matrix<double, u_size, 1>  u,double delta_time), 
                  Eigen::Matrix<double, x_size, x_size>  (*f_diff)(Eigen::Matrix<double, x_size, 1>  x,Eigen::Matrix<double, u_size, 1>  u,double delta_time),
                  Eigen::Matrix<double, x_size, 1>  (*normalize_state)(Eigen::Matrix<double, x_size, 1>  x)
                  ) : x(x_init), P(P_init), Q(Q), I(Eigen::Matrix<double, x_size, x_size>::Identity()), last_timestamp(init_time), f(f), f_diff(f_diff), normalize_state(normalize_state){}
                  
    

  void kalman_init(Eigen::Matrix<double, x_size, 1> x_init, Eigen::Matrix<double, x_size, x_size> P_init,double init_time){
    x=x_init;
    P=P_init;
    last_timestamp=init_time;
  }



  template<uint32_t v_size >
  void kalman_step(Eigen::Matrix<double, u_size, 1> u, 
                    Eigen::Matrix<double, v_size, 1> v, 
                    Eigen::Matrix<double, v_size, v_size> R, 
                    Eigen::Matrix<double, v_size, 1> (*h)(Eigen::Matrix<double, x_size, 1> x), 
                    Eigen::Matrix<double, v_size, x_size> (*h_diff)(Eigen::Matrix<double, x_size, 1> x), 
                    double timestamp){
    double delta_t = timestamp - last_timestamp;

    prediction_step(u,delta_t);
    update_step<v_size>(v,R,h,h_diff);
    last_timestamp = timestamp;
    }




  void prediction_step(Eigen::Matrix<double, u_size, 1> u,double delta_time){
    
    // predict state
    x = f(x,u,delta_time);
    //normalize state
    x = normalize_state(x);
    // get jacoian
    auto F = f_diff(x,u,delta_time);
    // predict covariance
    P = (F * P) *F.transpose() + Q;
    
  }




  template<uint32_t v_size>
  void update_step(Eigen::Matrix<double, v_size, 1> v,
                    Eigen::Matrix<double, v_size, v_size> R,
                    Eigen::Matrix<double, v_size, 1> (*h)(Eigen::Matrix<double, x_size, 1> x), 
                    Eigen::Matrix<double, v_size, x_size> (*h_diff)(Eigen::Matrix<double, x_size, 1> x) ){
    // get jacobian
    auto H = h_diff(x);
    // prediction error
    //auto error = v - h(x);
    // innovation covariance
    auto S = (H * P) * H.transpose() + R;
    // optimal kalmann gain
    //auto K = (P * H.transpose()) * S.inverse();

    Eigen::Matrix<double, x_size, v_size> K;
    K = (P * H.transpose()) * S.ldlt().solve(Eigen::Matrix<double, v_size, v_size>::Identity());

    //auto K = (P * H.transpose()) * S.ldlt().solve(Eigen::Matrix<double, v_size, v_size>::Identity()); //This might be better for numerical stability


    // update state with prediction error
    x = x +  K * (v - h(x)); 
    // normalise quaternion 
    x = normalize_state(x);
    // update covariance (Joseph form) 
    P = (I - K * H) * P * (I - K * H).transpose() + K * R * K.transpose();
    // update covariance (simple form)
    // auto P_new = (I - K *H) * P;
    }

  Eigen::Matrix<double, x_size, 1> get_x() const{ return x; }
  Eigen::Matrix<double, x_size, x_size> get_P() const{ return P; }
  double get_last_timestamp()const{ return last_timestamp; }
  
};






#endif