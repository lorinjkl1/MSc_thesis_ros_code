#ifndef CUSTOM_KALMAN_H
#define CUSTOM_KALMAN_H

#include <cstdio>
#include <memory>
#include <random>
#include <cmath>
#include <mutex>
#include <iostream>
#include <Eigen/Dense>
#include <Eigen/Geometry>


#include "gaus_splat_slam_cpp/extended_kalman.hpp"

class CustomKalman {
public:
  CustomKalman();

  Eigen::Matrix<double, 7, 1> get_pose_estimate() const;
  double get_last_timestamp() const;
  void imu_step(Eigen::Matrix<double, 6, 1> meas, double timestamp);
  void map_step(Eigen::Matrix<double, 7, 1> meas, double timestamp);

  void init(double init_time);

private:
  
  Eigen::Matrix<double, 16, 1> init_x();
  Eigen::Matrix<double, 16, 16> init_P();
  Eigen::Matrix<double, 16, 16> init_Q();


  static Eigen::Matrix<double, 16, 1> f(Eigen::Matrix<double, 16, 1> x,Eigen::Matrix<double, 6, 1> u,double delta_time);
  static Eigen::Matrix<double, 16, 16> f_diff (Eigen::Matrix<double, 16, 1> x,Eigen::Matrix<double, 6, 1>u,double delta_time);
  static Eigen::Matrix<double, 16, 16> f_diff_ana (Eigen::Matrix<double, 16, 1> x,Eigen::Matrix<double, 6, 1>u,double delta_time);
  static Eigen::Matrix<double, 16, 1> normalize_state(Eigen::Matrix<double, 16, 1> x);

  static Eigen::Matrix<double, 3, 1> h_gravity(Eigen::Matrix<double, 16, 1> x);
  static Eigen::Matrix<double, 3, 16> h_gravity_diff(Eigen::Matrix<double, 16, 1> x);
  static Eigen::Matrix<double, 3, 16> h_gravity_diff_ana(Eigen::Matrix<double, 16, 1> x);

  static Eigen::Matrix<double, 7, 1> h_map(Eigen::Matrix<double, 16, 1> x);
  static Eigen::Matrix<double, 7, 16> h_map_diff(Eigen::Matrix<double, 16, 1> x);
  static Eigen::Matrix<double, 7, 16> h_map_diff_num(Eigen::Matrix<double, 16, 1> x);

  static Eigen::Quaterniond omega_to_quat(Eigen::Matrix<double, 3, 1> omega, double delta_time);

  std::unique_ptr<ExtendedKalman<16, 6>> filter;
  static inline const Eigen::Matrix<double, 3, 1> g = Eigen::Matrix<double, 3, 1>(0.0, 0.0, -9.81);

  static inline Eigen::Matrix<double, 3, 4> dRv_dq(const Eigen::Quaterniond& q, const Eigen::Matrix<double, 3, 1>& v);
};



#endif