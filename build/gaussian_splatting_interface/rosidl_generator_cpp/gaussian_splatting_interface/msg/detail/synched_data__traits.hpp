// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from gaussian_splatting_interface:msg/SynchedData.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "gaussian_splatting_interface/msg/synched_data.hpp"


#ifndef GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__TRAITS_HPP_
#define GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "gaussian_splatting_interface/msg/detail/synched_data__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"
// Member 'pose'
#include "geometry_msgs/msg/detail/pose__traits.hpp"

namespace gaussian_splatting_interface
{

namespace msg
{

inline void to_flow_style_yaml(
  const SynchedData & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: pose
  {
    out << "pose: ";
    to_flow_style_yaml(msg.pose, out);
    out << ", ";
  }

  // member: cam_matrix
  {
    if (msg.cam_matrix.size() == 0) {
      out << "cam_matrix: []";
    } else {
      out << "cam_matrix: [";
      size_t pending_items = msg.cam_matrix.size();
      for (auto item : msg.cam_matrix) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: dist_coeffs
  {
    if (msg.dist_coeffs.size() == 0) {
      out << "dist_coeffs: []";
    } else {
      out << "dist_coeffs: [";
      size_t pending_items = msg.dist_coeffs.size();
      for (auto item : msg.dist_coeffs) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: height
  {
    out << "height: ";
    rosidl_generator_traits::value_to_yaml(msg.height, out);
    out << ", ";
  }

  // member: width
  {
    out << "width: ";
    rosidl_generator_traits::value_to_yaml(msg.width, out);
    out << ", ";
  }

  // member: image
  {
    if (msg.image.size() == 0) {
      out << "image: []";
    } else {
      out << "image: [";
      size_t pending_items = msg.image.size();
      for (auto item : msg.image) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: depth
  {
    if (msg.depth.size() == 0) {
      out << "depth: []";
    } else {
      out << "depth: [";
      size_t pending_items = msg.depth.size();
      for (auto item : msg.depth) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const SynchedData & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: pose
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pose:\n";
    to_block_style_yaml(msg.pose, out, indentation + 2);
  }

  // member: cam_matrix
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.cam_matrix.size() == 0) {
      out << "cam_matrix: []\n";
    } else {
      out << "cam_matrix:\n";
      for (auto item : msg.cam_matrix) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: dist_coeffs
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.dist_coeffs.size() == 0) {
      out << "dist_coeffs: []\n";
    } else {
      out << "dist_coeffs:\n";
      for (auto item : msg.dist_coeffs) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: height
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "height: ";
    rosidl_generator_traits::value_to_yaml(msg.height, out);
    out << "\n";
  }

  // member: width
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "width: ";
    rosidl_generator_traits::value_to_yaml(msg.width, out);
    out << "\n";
  }

  // member: image
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.image.size() == 0) {
      out << "image: []\n";
    } else {
      out << "image:\n";
      for (auto item : msg.image) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: depth
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.depth.size() == 0) {
      out << "depth: []\n";
    } else {
      out << "depth:\n";
      for (auto item : msg.depth) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const SynchedData & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace gaussian_splatting_interface

namespace rosidl_generator_traits
{

[[deprecated("use gaussian_splatting_interface::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const gaussian_splatting_interface::msg::SynchedData & msg,
  std::ostream & out, size_t indentation = 0)
{
  gaussian_splatting_interface::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use gaussian_splatting_interface::msg::to_yaml() instead")]]
inline std::string to_yaml(const gaussian_splatting_interface::msg::SynchedData & msg)
{
  return gaussian_splatting_interface::msg::to_yaml(msg);
}

template<>
inline const char * data_type<gaussian_splatting_interface::msg::SynchedData>()
{
  return "gaussian_splatting_interface::msg::SynchedData";
}

template<>
inline const char * name<gaussian_splatting_interface::msg::SynchedData>()
{
  return "gaussian_splatting_interface/msg/SynchedData";
}

template<>
struct has_fixed_size<gaussian_splatting_interface::msg::SynchedData>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<gaussian_splatting_interface::msg::SynchedData>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<gaussian_splatting_interface::msg::SynchedData>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__TRAITS_HPP_
