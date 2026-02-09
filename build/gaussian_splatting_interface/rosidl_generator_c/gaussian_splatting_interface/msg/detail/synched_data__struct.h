// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from gaussian_splatting_interface:msg/SynchedData.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "gaussian_splatting_interface/msg/synched_data.h"


#ifndef GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__STRUCT_H_
#define GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'pose'
#include "geometry_msgs/msg/detail/pose__struct.h"
// Member 'image'
// Member 'depth'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in msg/SynchedData in the package gaussian_splatting_interface.
typedef struct gaussian_splatting_interface__msg__SynchedData
{
  std_msgs__msg__Header header;
  geometry_msgs__msg__Pose pose;
  double cam_matrix[9];
  double dist_coeffs[5];
  uint32_t height;
  uint32_t width;
  rosidl_runtime_c__uint8__Sequence image;
  rosidl_runtime_c__uint16__Sequence depth;
} gaussian_splatting_interface__msg__SynchedData;

// Struct for a sequence of gaussian_splatting_interface__msg__SynchedData.
typedef struct gaussian_splatting_interface__msg__SynchedData__Sequence
{
  gaussian_splatting_interface__msg__SynchedData * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} gaussian_splatting_interface__msg__SynchedData__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__STRUCT_H_
