// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from gaussian_splatting_interface:msg/SynchedData.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "gaussian_splatting_interface/msg/detail/synched_data__rosidl_typesupport_introspection_c.h"
#include "gaussian_splatting_interface/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "gaussian_splatting_interface/msg/detail/synched_data__functions.h"
#include "gaussian_splatting_interface/msg/detail/synched_data__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `pose`
#include "geometry_msgs/msg/pose.h"
// Member `pose`
#include "geometry_msgs/msg/detail/pose__rosidl_typesupport_introspection_c.h"
// Member `image`
// Member `depth`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  gaussian_splatting_interface__msg__SynchedData__init(message_memory);
}

void gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_fini_function(void * message_memory)
{
  gaussian_splatting_interface__msg__SynchedData__fini(message_memory);
}

size_t gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__size_function__SynchedData__cam_matrix(
  const void * untyped_member)
{
  (void)untyped_member;
  return 9;
}

const void * gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_const_function__SynchedData__cam_matrix(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_function__SynchedData__cam_matrix(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__fetch_function__SynchedData__cam_matrix(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_const_function__SynchedData__cam_matrix(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__assign_function__SynchedData__cam_matrix(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_function__SynchedData__cam_matrix(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__size_function__SynchedData__dist_coeffs(
  const void * untyped_member)
{
  (void)untyped_member;
  return 5;
}

const void * gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_const_function__SynchedData__dist_coeffs(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_function__SynchedData__dist_coeffs(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__fetch_function__SynchedData__dist_coeffs(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_const_function__SynchedData__dist_coeffs(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__assign_function__SynchedData__dist_coeffs(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_function__SynchedData__dist_coeffs(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__size_function__SynchedData__image(
  const void * untyped_member)
{
  const rosidl_runtime_c__uint8__Sequence * member =
    (const rosidl_runtime_c__uint8__Sequence *)(untyped_member);
  return member->size;
}

const void * gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_const_function__SynchedData__image(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__uint8__Sequence * member =
    (const rosidl_runtime_c__uint8__Sequence *)(untyped_member);
  return &member->data[index];
}

void * gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_function__SynchedData__image(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__uint8__Sequence * member =
    (rosidl_runtime_c__uint8__Sequence *)(untyped_member);
  return &member->data[index];
}

void gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__fetch_function__SynchedData__image(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const uint8_t * item =
    ((const uint8_t *)
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_const_function__SynchedData__image(untyped_member, index));
  uint8_t * value =
    (uint8_t *)(untyped_value);
  *value = *item;
}

void gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__assign_function__SynchedData__image(
  void * untyped_member, size_t index, const void * untyped_value)
{
  uint8_t * item =
    ((uint8_t *)
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_function__SynchedData__image(untyped_member, index));
  const uint8_t * value =
    (const uint8_t *)(untyped_value);
  *item = *value;
}

bool gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__resize_function__SynchedData__image(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__uint8__Sequence * member =
    (rosidl_runtime_c__uint8__Sequence *)(untyped_member);
  rosidl_runtime_c__uint8__Sequence__fini(member);
  return rosidl_runtime_c__uint8__Sequence__init(member, size);
}

size_t gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__size_function__SynchedData__depth(
  const void * untyped_member)
{
  const rosidl_runtime_c__uint16__Sequence * member =
    (const rosidl_runtime_c__uint16__Sequence *)(untyped_member);
  return member->size;
}

const void * gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_const_function__SynchedData__depth(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__uint16__Sequence * member =
    (const rosidl_runtime_c__uint16__Sequence *)(untyped_member);
  return &member->data[index];
}

void * gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_function__SynchedData__depth(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__uint16__Sequence * member =
    (rosidl_runtime_c__uint16__Sequence *)(untyped_member);
  return &member->data[index];
}

void gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__fetch_function__SynchedData__depth(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const uint16_t * item =
    ((const uint16_t *)
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_const_function__SynchedData__depth(untyped_member, index));
  uint16_t * value =
    (uint16_t *)(untyped_value);
  *value = *item;
}

void gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__assign_function__SynchedData__depth(
  void * untyped_member, size_t index, const void * untyped_value)
{
  uint16_t * item =
    ((uint16_t *)
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_function__SynchedData__depth(untyped_member, index));
  const uint16_t * value =
    (const uint16_t *)(untyped_value);
  *item = *value;
}

bool gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__resize_function__SynchedData__depth(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__uint16__Sequence * member =
    (rosidl_runtime_c__uint16__Sequence *)(untyped_member);
  rosidl_runtime_c__uint16__Sequence__fini(member);
  return rosidl_runtime_c__uint16__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_message_member_array[8] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface__msg__SynchedData, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "pose",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface__msg__SynchedData, pose),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "cam_matrix",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    9,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface__msg__SynchedData, cam_matrix),  // bytes offset in struct
    NULL,  // default value
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__size_function__SynchedData__cam_matrix,  // size() function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_const_function__SynchedData__cam_matrix,  // get_const(index) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_function__SynchedData__cam_matrix,  // get(index) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__fetch_function__SynchedData__cam_matrix,  // fetch(index, &value) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__assign_function__SynchedData__cam_matrix,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "dist_coeffs",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    5,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface__msg__SynchedData, dist_coeffs),  // bytes offset in struct
    NULL,  // default value
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__size_function__SynchedData__dist_coeffs,  // size() function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_const_function__SynchedData__dist_coeffs,  // get_const(index) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_function__SynchedData__dist_coeffs,  // get(index) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__fetch_function__SynchedData__dist_coeffs,  // fetch(index, &value) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__assign_function__SynchedData__dist_coeffs,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "height",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface__msg__SynchedData, height),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "width",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface__msg__SynchedData, width),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "image",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface__msg__SynchedData, image),  // bytes offset in struct
    NULL,  // default value
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__size_function__SynchedData__image,  // size() function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_const_function__SynchedData__image,  // get_const(index) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_function__SynchedData__image,  // get(index) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__fetch_function__SynchedData__image,  // fetch(index, &value) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__assign_function__SynchedData__image,  // assign(index, value) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__resize_function__SynchedData__image  // resize(index) function pointer
  },
  {
    "depth",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT16,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface__msg__SynchedData, depth),  // bytes offset in struct
    NULL,  // default value
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__size_function__SynchedData__depth,  // size() function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_const_function__SynchedData__depth,  // get_const(index) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__get_function__SynchedData__depth,  // get(index) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__fetch_function__SynchedData__depth,  // fetch(index, &value) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__assign_function__SynchedData__depth,  // assign(index, value) function pointer
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__resize_function__SynchedData__depth  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_message_members = {
  "gaussian_splatting_interface__msg",  // message namespace
  "SynchedData",  // message name
  8,  // number of fields
  sizeof(gaussian_splatting_interface__msg__SynchedData),
  false,  // has_any_key_member_
  gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_message_member_array,  // message members
  gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_init_function,  // function to initialize message memory (memory has to be allocated)
  gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_message_type_support_handle = {
  0,
  &gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_message_members,
  get_message_typesupport_handle_function,
  &gaussian_splatting_interface__msg__SynchedData__get_type_hash,
  &gaussian_splatting_interface__msg__SynchedData__get_type_description,
  &gaussian_splatting_interface__msg__SynchedData__get_type_description_sources,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_gaussian_splatting_interface
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, gaussian_splatting_interface, msg, SynchedData)() {
  gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, geometry_msgs, msg, Pose)();
  if (!gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_message_type_support_handle.typesupport_identifier) {
    gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &gaussian_splatting_interface__msg__SynchedData__rosidl_typesupport_introspection_c__SynchedData_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
