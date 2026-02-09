// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from gaussian_splatting_interface:msg/SynchedData.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "gaussian_splatting_interface/msg/synched_data.hpp"


#ifndef GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__BUILDER_HPP_
#define GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "gaussian_splatting_interface/msg/detail/synched_data__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace gaussian_splatting_interface
{

namespace msg
{

namespace builder
{

class Init_SynchedData_depth
{
public:
  explicit Init_SynchedData_depth(::gaussian_splatting_interface::msg::SynchedData & msg)
  : msg_(msg)
  {}
  ::gaussian_splatting_interface::msg::SynchedData depth(::gaussian_splatting_interface::msg::SynchedData::_depth_type arg)
  {
    msg_.depth = std::move(arg);
    return std::move(msg_);
  }

private:
  ::gaussian_splatting_interface::msg::SynchedData msg_;
};

class Init_SynchedData_image
{
public:
  explicit Init_SynchedData_image(::gaussian_splatting_interface::msg::SynchedData & msg)
  : msg_(msg)
  {}
  Init_SynchedData_depth image(::gaussian_splatting_interface::msg::SynchedData::_image_type arg)
  {
    msg_.image = std::move(arg);
    return Init_SynchedData_depth(msg_);
  }

private:
  ::gaussian_splatting_interface::msg::SynchedData msg_;
};

class Init_SynchedData_width
{
public:
  explicit Init_SynchedData_width(::gaussian_splatting_interface::msg::SynchedData & msg)
  : msg_(msg)
  {}
  Init_SynchedData_image width(::gaussian_splatting_interface::msg::SynchedData::_width_type arg)
  {
    msg_.width = std::move(arg);
    return Init_SynchedData_image(msg_);
  }

private:
  ::gaussian_splatting_interface::msg::SynchedData msg_;
};

class Init_SynchedData_height
{
public:
  explicit Init_SynchedData_height(::gaussian_splatting_interface::msg::SynchedData & msg)
  : msg_(msg)
  {}
  Init_SynchedData_width height(::gaussian_splatting_interface::msg::SynchedData::_height_type arg)
  {
    msg_.height = std::move(arg);
    return Init_SynchedData_width(msg_);
  }

private:
  ::gaussian_splatting_interface::msg::SynchedData msg_;
};

class Init_SynchedData_dist_coeffs
{
public:
  explicit Init_SynchedData_dist_coeffs(::gaussian_splatting_interface::msg::SynchedData & msg)
  : msg_(msg)
  {}
  Init_SynchedData_height dist_coeffs(::gaussian_splatting_interface::msg::SynchedData::_dist_coeffs_type arg)
  {
    msg_.dist_coeffs = std::move(arg);
    return Init_SynchedData_height(msg_);
  }

private:
  ::gaussian_splatting_interface::msg::SynchedData msg_;
};

class Init_SynchedData_cam_matrix
{
public:
  explicit Init_SynchedData_cam_matrix(::gaussian_splatting_interface::msg::SynchedData & msg)
  : msg_(msg)
  {}
  Init_SynchedData_dist_coeffs cam_matrix(::gaussian_splatting_interface::msg::SynchedData::_cam_matrix_type arg)
  {
    msg_.cam_matrix = std::move(arg);
    return Init_SynchedData_dist_coeffs(msg_);
  }

private:
  ::gaussian_splatting_interface::msg::SynchedData msg_;
};

class Init_SynchedData_pose
{
public:
  explicit Init_SynchedData_pose(::gaussian_splatting_interface::msg::SynchedData & msg)
  : msg_(msg)
  {}
  Init_SynchedData_cam_matrix pose(::gaussian_splatting_interface::msg::SynchedData::_pose_type arg)
  {
    msg_.pose = std::move(arg);
    return Init_SynchedData_cam_matrix(msg_);
  }

private:
  ::gaussian_splatting_interface::msg::SynchedData msg_;
};

class Init_SynchedData_header
{
public:
  Init_SynchedData_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_SynchedData_pose header(::gaussian_splatting_interface::msg::SynchedData::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_SynchedData_pose(msg_);
  }

private:
  ::gaussian_splatting_interface::msg::SynchedData msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::gaussian_splatting_interface::msg::SynchedData>()
{
  return gaussian_splatting_interface::msg::builder::Init_SynchedData_header();
}

}  // namespace gaussian_splatting_interface

#endif  // GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__BUILDER_HPP_
