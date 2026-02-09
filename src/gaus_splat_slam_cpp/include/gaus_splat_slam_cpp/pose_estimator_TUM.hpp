#ifndef POSE_ESTIMATOR_TUM_H
#define POSE_ESTIMATOR_TUM_H

#include <cstdio>
//#include <chrono>
#include <vector>
#include <memory>
#include <string>
#include <array>
#include <cstdint>

//#define _USE_MATH_DEFINES
//#include <math.h>

#include <stdint.h>
#include <Eigen/Core>
#include <Eigen/Geometry>
#include <Eigen/Dense>
#include <opencv2/opencv.hpp>
//#include <opencv2/imgcodecs.hpp>
#include <cv_bridge/cv_bridge.hpp>


#include "rclcpp/rclcpp.hpp"
//#include "tf2_eigen/tf2_eigen.hpp"
#include "rclcpp/qos.hpp"
#include "sensor_msgs/msg/imu.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
//#include "geometry_msgs/msg/point.hpp"
//#include "geometry_msgs/msg/quaternion.hpp"
#include "tf2_ros/static_transform_broadcaster.hpp"

#include "sensor_msgs/msg/camera_info.hpp"
#include "sensor_msgs/msg/compressed_image.hpp"

//#include "compressed_image_transport/compressed_subscriber.hpp"
#include "compressed_depth_image_transport/codec.hpp"

//#include "compressed_depth_image_transport/compressed_depth_transport_plugin.hpp"
#include "sensor_msgs/image_encodings.hpp"

//#include "realsense2_camera_msgs/msg/rgbd.hpp"
#include "gaussian_splatting_interface/msg/synched_data.hpp"

#include "gaus_splat_slam_cpp/ringbuffer.hpp"
#include "gaus_splat_slam_cpp/custom_kalman.hpp"
#include "gaus_splat_slam_cpp/perf_debug_timer.hpp"


#define USE_DATASET true
#define DEBUG_VIEWS false

class PoseEstimatorNode_TUM : public rclcpp::Node
{
public:
  PoseEstimatorNode_TUM();

private:

  void imu_cb(sensor_msgs::msg::Imu::UniquePtr msg);
  void map_cb(geometry_msgs::msg::PoseStamped::UniquePtr msg);
  #if USE_DATASET
    void image_cb(sensor_msgs::msg::Image::UniquePtr msg);
    void depth_cb(sensor_msgs::msg::Image::UniquePtr msg);
  #else
    void image_cb(sensor_msgs::msg::CompressedImage::UniquePtr msg);
    void depth_cb(sensor_msgs::msg::CompressedImage::UniquePtr msg);
  #endif
  void cam_info_cb(sensor_msgs::msg::CameraInfo::UniquePtr msg);

  void publish_static_tf();
  void update_kalman_to_timestamp(double timestamp);
  void publish_sync();

  void preprocess_depth(cv::Mat* depth);
  void preprocess_color(cv::Mat* image);

  Eigen::Matrix<double, 3, 1> correct_accel_meas(Eigen::Matrix<double, 3, 1> meas)const {
    Eigen::Matrix<double, 3, 1> accel_calib_center;
    //accel_calib_center << 0, 0, 0;
    accel_calib_center << -0.05944571,  0.0189804 , -0.0532593;

    Eigen::Matrix<double, 3, 3> accel_calib_elipsoid;
    //accel_calib_elipsoid << 1, 0, 0,
    //                        0, 1, 0,
    //                        0, 0, 1;
    accel_calib_elipsoid << 1.00048126, -0.00264365, -0.00164725,
                            -0.00264365,  1.00003411, -0.00354896,
                            -0.00164725, -0.00354896,  1.00062792;

    return accel_calib_elipsoid * (meas - accel_calib_center);
  }

  // subscribers
  rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub;
  //rclcpp::Subscription<realsense2_camera_msgs::msg::RGBD>::SharedPtr cam_sub;
  rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr map_sub;
  rclcpp::Subscription<sensor_msgs::msg::CameraInfo>::SharedPtr cam_info_sub;
  #if USE_DATASET
    rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr image_sub;
    rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr depth_sub;
  #else
    rclcpp::Subscription<sensor_msgs::msg::CompressedImage>::SharedPtr image_sub;
    rclcpp::Subscription<sensor_msgs::msg::CompressedImage>::SharedPtr depth_sub;
  #endif


    

  // publishers
  std::shared_ptr<tf2_ros::StaticTransformBroadcaster> tf2_pub;
  rclcpp::Publisher<gaussian_splatting_interface::msg::SynchedData>::SharedPtr sync_pub;
  rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr pose_pub;
  rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr imu_pose_pub;


  Eigen::Matrix<double, 6, 3> median_filter;
  Eigen::Matrix<double, 6, 1> lowpass_filter;


  //const Eigen::Matrix<double, 3, 1> accel_calib_center;
  //const Eigen::Matrix<double, 3, 3> accel_calib_elipsoid;
  Eigen::Matrix<double, 7, 1> prev_pose; 
  std::unique_ptr<CustomKalman> kalman;
  //RingBuffer<std::array<double,6>,1024> imu_buffer;
  #if USE_DATASET
  std::unique_ptr<RingBuffer<Eigen::Matrix<double, 7, 1>,10000>> imu_buffer;
  #else
  std::unique_ptr<RingBuffer<Eigen::Matrix<double, 7, 1>,1024>> imu_buffer;
  #endif
  std::unique_ptr<PerfDebugTimer> perf_cnt;
  std::unique_ptr<PerfDebugTimer> perf_cnt_2;


  // maybe add more variables from the callbacks, if the allocation takes too much time...
  //std::unique_ptr<gaussian_splatting_interface::msg::SynchedData> sync_msg;
  #if USE_DATASET
    std::shared_ptr<sensor_msgs::msg::Image> image_msg;
    std::shared_ptr<sensor_msgs::msg::Image> depth_msg;
  #else
    std::unique_ptr<sensor_msgs::msg::CompressedImage> image_msg;
    std::shared_ptr<sensor_msgs::msg::CompressedImage> depth_msg;
  #endif

  std::unique_ptr<sensor_msgs::msg::CameraInfo> cam_info_msg;


  int32_t start_secs = 0;

  const bool publish_high_frequency_pose_estimate = false;



};










#endif