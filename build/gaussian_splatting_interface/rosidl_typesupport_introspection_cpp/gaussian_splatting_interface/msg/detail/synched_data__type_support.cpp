// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from gaussian_splatting_interface:msg/SynchedData.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "gaussian_splatting_interface/msg/detail/synched_data__functions.h"
#include "gaussian_splatting_interface/msg/detail/synched_data__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace gaussian_splatting_interface
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void SynchedData_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) gaussian_splatting_interface::msg::SynchedData(_init);
}

void SynchedData_fini_function(void * message_memory)
{
  auto typed_message = static_cast<gaussian_splatting_interface::msg::SynchedData *>(message_memory);
  typed_message->~SynchedData();
}

size_t size_function__SynchedData__cam_matrix(const void * untyped_member)
{
  (void)untyped_member;
  return 9;
}

const void * get_const_function__SynchedData__cam_matrix(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<double, 9> *>(untyped_member);
  return &member[index];
}

void * get_function__SynchedData__cam_matrix(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<double, 9> *>(untyped_member);
  return &member[index];
}

void fetch_function__SynchedData__cam_matrix(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__SynchedData__cam_matrix(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__SynchedData__cam_matrix(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__SynchedData__cam_matrix(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

size_t size_function__SynchedData__dist_coeffs(const void * untyped_member)
{
  (void)untyped_member;
  return 5;
}

const void * get_const_function__SynchedData__dist_coeffs(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<double, 5> *>(untyped_member);
  return &member[index];
}

void * get_function__SynchedData__dist_coeffs(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<double, 5> *>(untyped_member);
  return &member[index];
}

void fetch_function__SynchedData__dist_coeffs(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__SynchedData__dist_coeffs(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__SynchedData__dist_coeffs(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__SynchedData__dist_coeffs(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

size_t size_function__SynchedData__image(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<uint8_t> *>(untyped_member);
  return member->size();
}

const void * get_const_function__SynchedData__image(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<uint8_t> *>(untyped_member);
  return &member[index];
}

void * get_function__SynchedData__image(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<uint8_t> *>(untyped_member);
  return &member[index];
}

void fetch_function__SynchedData__image(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const uint8_t *>(
    get_const_function__SynchedData__image(untyped_member, index));
  auto & value = *reinterpret_cast<uint8_t *>(untyped_value);
  value = item;
}

void assign_function__SynchedData__image(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<uint8_t *>(
    get_function__SynchedData__image(untyped_member, index));
  const auto & value = *reinterpret_cast<const uint8_t *>(untyped_value);
  item = value;
}

void resize_function__SynchedData__image(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<uint8_t> *>(untyped_member);
  member->resize(size);
}

size_t size_function__SynchedData__depth(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<uint16_t> *>(untyped_member);
  return member->size();
}

const void * get_const_function__SynchedData__depth(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<uint16_t> *>(untyped_member);
  return &member[index];
}

void * get_function__SynchedData__depth(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<uint16_t> *>(untyped_member);
  return &member[index];
}

void fetch_function__SynchedData__depth(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const uint16_t *>(
    get_const_function__SynchedData__depth(untyped_member, index));
  auto & value = *reinterpret_cast<uint16_t *>(untyped_value);
  value = item;
}

void assign_function__SynchedData__depth(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<uint16_t *>(
    get_function__SynchedData__depth(untyped_member, index));
  const auto & value = *reinterpret_cast<const uint16_t *>(untyped_value);
  item = value;
}

void resize_function__SynchedData__depth(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<uint16_t> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember SynchedData_message_member_array[8] = {
  {
    "header",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<std_msgs::msg::Header>(),  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface::msg::SynchedData, header),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "pose",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<geometry_msgs::msg::Pose>(),  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface::msg::SynchedData, pose),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "cam_matrix",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    9,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface::msg::SynchedData, cam_matrix),  // bytes offset in struct
    nullptr,  // default value
    size_function__SynchedData__cam_matrix,  // size() function pointer
    get_const_function__SynchedData__cam_matrix,  // get_const(index) function pointer
    get_function__SynchedData__cam_matrix,  // get(index) function pointer
    fetch_function__SynchedData__cam_matrix,  // fetch(index, &value) function pointer
    assign_function__SynchedData__cam_matrix,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "dist_coeffs",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    5,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface::msg::SynchedData, dist_coeffs),  // bytes offset in struct
    nullptr,  // default value
    size_function__SynchedData__dist_coeffs,  // size() function pointer
    get_const_function__SynchedData__dist_coeffs,  // get_const(index) function pointer
    get_function__SynchedData__dist_coeffs,  // get(index) function pointer
    fetch_function__SynchedData__dist_coeffs,  // fetch(index, &value) function pointer
    assign_function__SynchedData__dist_coeffs,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "height",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface::msg::SynchedData, height),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "width",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface::msg::SynchedData, width),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "image",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface::msg::SynchedData, image),  // bytes offset in struct
    nullptr,  // default value
    size_function__SynchedData__image,  // size() function pointer
    get_const_function__SynchedData__image,  // get_const(index) function pointer
    get_function__SynchedData__image,  // get(index) function pointer
    fetch_function__SynchedData__image,  // fetch(index, &value) function pointer
    assign_function__SynchedData__image,  // assign(index, value) function pointer
    resize_function__SynchedData__image  // resize(index) function pointer
  },
  {
    "depth",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT16,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(gaussian_splatting_interface::msg::SynchedData, depth),  // bytes offset in struct
    nullptr,  // default value
    size_function__SynchedData__depth,  // size() function pointer
    get_const_function__SynchedData__depth,  // get_const(index) function pointer
    get_function__SynchedData__depth,  // get(index) function pointer
    fetch_function__SynchedData__depth,  // fetch(index, &value) function pointer
    assign_function__SynchedData__depth,  // assign(index, value) function pointer
    resize_function__SynchedData__depth  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers SynchedData_message_members = {
  "gaussian_splatting_interface::msg",  // message namespace
  "SynchedData",  // message name
  8,  // number of fields
  sizeof(gaussian_splatting_interface::msg::SynchedData),
  false,  // has_any_key_member_
  SynchedData_message_member_array,  // message members
  SynchedData_init_function,  // function to initialize message memory (memory has to be allocated)
  SynchedData_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t SynchedData_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &SynchedData_message_members,
  get_message_typesupport_handle_function,
  &gaussian_splatting_interface__msg__SynchedData__get_type_hash,
  &gaussian_splatting_interface__msg__SynchedData__get_type_description,
  &gaussian_splatting_interface__msg__SynchedData__get_type_description_sources,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace gaussian_splatting_interface


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<gaussian_splatting_interface::msg::SynchedData>()
{
  return &::gaussian_splatting_interface::msg::rosidl_typesupport_introspection_cpp::SynchedData_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, gaussian_splatting_interface, msg, SynchedData)() {
  return &::gaussian_splatting_interface::msg::rosidl_typesupport_introspection_cpp::SynchedData_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
