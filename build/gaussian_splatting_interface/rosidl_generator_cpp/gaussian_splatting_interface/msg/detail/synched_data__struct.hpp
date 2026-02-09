// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from gaussian_splatting_interface:msg/SynchedData.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "gaussian_splatting_interface/msg/synched_data.hpp"


#ifndef GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__STRUCT_HPP_
#define GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"
// Member 'pose'
#include "geometry_msgs/msg/detail/pose__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__gaussian_splatting_interface__msg__SynchedData __attribute__((deprecated))
#else
# define DEPRECATED__gaussian_splatting_interface__msg__SynchedData __declspec(deprecated)
#endif

namespace gaussian_splatting_interface
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct SynchedData_
{
  using Type = SynchedData_<ContainerAllocator>;

  explicit SynchedData_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init),
    pose(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      std::fill<typename std::array<double, 9>::iterator, double>(this->cam_matrix.begin(), this->cam_matrix.end(), 0.0);
      std::fill<typename std::array<double, 5>::iterator, double>(this->dist_coeffs.begin(), this->dist_coeffs.end(), 0.0);
      this->height = 0ul;
      this->width = 0ul;
    }
  }

  explicit SynchedData_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    pose(_alloc, _init),
    cam_matrix(_alloc),
    dist_coeffs(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      std::fill<typename std::array<double, 9>::iterator, double>(this->cam_matrix.begin(), this->cam_matrix.end(), 0.0);
      std::fill<typename std::array<double, 5>::iterator, double>(this->dist_coeffs.begin(), this->dist_coeffs.end(), 0.0);
      this->height = 0ul;
      this->width = 0ul;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _pose_type =
    geometry_msgs::msg::Pose_<ContainerAllocator>;
  _pose_type pose;
  using _cam_matrix_type =
    std::array<double, 9>;
  _cam_matrix_type cam_matrix;
  using _dist_coeffs_type =
    std::array<double, 5>;
  _dist_coeffs_type dist_coeffs;
  using _height_type =
    uint32_t;
  _height_type height;
  using _width_type =
    uint32_t;
  _width_type width;
  using _image_type =
    std::vector<uint8_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<uint8_t>>;
  _image_type image;
  using _depth_type =
    std::vector<uint16_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<uint16_t>>;
  _depth_type depth;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__pose(
    const geometry_msgs::msg::Pose_<ContainerAllocator> & _arg)
  {
    this->pose = _arg;
    return *this;
  }
  Type & set__cam_matrix(
    const std::array<double, 9> & _arg)
  {
    this->cam_matrix = _arg;
    return *this;
  }
  Type & set__dist_coeffs(
    const std::array<double, 5> & _arg)
  {
    this->dist_coeffs = _arg;
    return *this;
  }
  Type & set__height(
    const uint32_t & _arg)
  {
    this->height = _arg;
    return *this;
  }
  Type & set__width(
    const uint32_t & _arg)
  {
    this->width = _arg;
    return *this;
  }
  Type & set__image(
    const std::vector<uint8_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<uint8_t>> & _arg)
  {
    this->image = _arg;
    return *this;
  }
  Type & set__depth(
    const std::vector<uint16_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<uint16_t>> & _arg)
  {
    this->depth = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    gaussian_splatting_interface::msg::SynchedData_<ContainerAllocator> *;
  using ConstRawPtr =
    const gaussian_splatting_interface::msg::SynchedData_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<gaussian_splatting_interface::msg::SynchedData_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<gaussian_splatting_interface::msg::SynchedData_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      gaussian_splatting_interface::msg::SynchedData_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<gaussian_splatting_interface::msg::SynchedData_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      gaussian_splatting_interface::msg::SynchedData_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<gaussian_splatting_interface::msg::SynchedData_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<gaussian_splatting_interface::msg::SynchedData_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<gaussian_splatting_interface::msg::SynchedData_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__gaussian_splatting_interface__msg__SynchedData
    std::shared_ptr<gaussian_splatting_interface::msg::SynchedData_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__gaussian_splatting_interface__msg__SynchedData
    std::shared_ptr<gaussian_splatting_interface::msg::SynchedData_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const SynchedData_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->pose != other.pose) {
      return false;
    }
    if (this->cam_matrix != other.cam_matrix) {
      return false;
    }
    if (this->dist_coeffs != other.dist_coeffs) {
      return false;
    }
    if (this->height != other.height) {
      return false;
    }
    if (this->width != other.width) {
      return false;
    }
    if (this->image != other.image) {
      return false;
    }
    if (this->depth != other.depth) {
      return false;
    }
    return true;
  }
  bool operator!=(const SynchedData_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct SynchedData_

// alias to use template instance with default allocator
using SynchedData =
  gaussian_splatting_interface::msg::SynchedData_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace gaussian_splatting_interface

#endif  // GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__STRUCT_HPP_
