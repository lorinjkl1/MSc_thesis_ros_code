// generated from rosidl_typesupport_fastrtps_c/resource/idl__rosidl_typesupport_fastrtps_c.h.em
// with input from gaussian_splatting_interface:msg/SynchedData.idl
// generated code does not contain a copyright notice
#ifndef GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
#define GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_


#include <stddef.h>
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "gaussian_splatting_interface/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "gaussian_splatting_interface/msg/detail/synched_data__struct.h"
#include "fastcdr/Cdr.h"

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_gaussian_splatting_interface
bool cdr_serialize_gaussian_splatting_interface__msg__SynchedData(
  const gaussian_splatting_interface__msg__SynchedData * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_gaussian_splatting_interface
bool cdr_deserialize_gaussian_splatting_interface__msg__SynchedData(
  eprosima::fastcdr::Cdr &,
  gaussian_splatting_interface__msg__SynchedData * ros_message);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_gaussian_splatting_interface
size_t get_serialized_size_gaussian_splatting_interface__msg__SynchedData(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_gaussian_splatting_interface
size_t max_serialized_size_gaussian_splatting_interface__msg__SynchedData(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_gaussian_splatting_interface
bool cdr_serialize_key_gaussian_splatting_interface__msg__SynchedData(
  const gaussian_splatting_interface__msg__SynchedData * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_gaussian_splatting_interface
size_t get_serialized_size_key_gaussian_splatting_interface__msg__SynchedData(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_gaussian_splatting_interface
size_t max_serialized_size_key_gaussian_splatting_interface__msg__SynchedData(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_gaussian_splatting_interface
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, gaussian_splatting_interface, msg, SynchedData)();

#ifdef __cplusplus
}
#endif

#endif  // GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
