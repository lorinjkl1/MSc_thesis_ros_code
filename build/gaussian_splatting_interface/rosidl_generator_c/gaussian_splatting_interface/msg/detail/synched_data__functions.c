// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from gaussian_splatting_interface:msg/SynchedData.idl
// generated code does not contain a copyright notice
#include "gaussian_splatting_interface/msg/detail/synched_data__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `pose`
#include "geometry_msgs/msg/detail/pose__functions.h"
// Member `image`
// Member `depth`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

bool
gaussian_splatting_interface__msg__SynchedData__init(gaussian_splatting_interface__msg__SynchedData * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    gaussian_splatting_interface__msg__SynchedData__fini(msg);
    return false;
  }
  // pose
  if (!geometry_msgs__msg__Pose__init(&msg->pose)) {
    gaussian_splatting_interface__msg__SynchedData__fini(msg);
    return false;
  }
  // cam_matrix
  // dist_coeffs
  // height
  // width
  // image
  if (!rosidl_runtime_c__uint8__Sequence__init(&msg->image, 0)) {
    gaussian_splatting_interface__msg__SynchedData__fini(msg);
    return false;
  }
  // depth
  if (!rosidl_runtime_c__uint16__Sequence__init(&msg->depth, 0)) {
    gaussian_splatting_interface__msg__SynchedData__fini(msg);
    return false;
  }
  return true;
}

void
gaussian_splatting_interface__msg__SynchedData__fini(gaussian_splatting_interface__msg__SynchedData * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // pose
  geometry_msgs__msg__Pose__fini(&msg->pose);
  // cam_matrix
  // dist_coeffs
  // height
  // width
  // image
  rosidl_runtime_c__uint8__Sequence__fini(&msg->image);
  // depth
  rosidl_runtime_c__uint16__Sequence__fini(&msg->depth);
}

bool
gaussian_splatting_interface__msg__SynchedData__are_equal(const gaussian_splatting_interface__msg__SynchedData * lhs, const gaussian_splatting_interface__msg__SynchedData * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // pose
  if (!geometry_msgs__msg__Pose__are_equal(
      &(lhs->pose), &(rhs->pose)))
  {
    return false;
  }
  // cam_matrix
  for (size_t i = 0; i < 9; ++i) {
    if (lhs->cam_matrix[i] != rhs->cam_matrix[i]) {
      return false;
    }
  }
  // dist_coeffs
  for (size_t i = 0; i < 5; ++i) {
    if (lhs->dist_coeffs[i] != rhs->dist_coeffs[i]) {
      return false;
    }
  }
  // height
  if (lhs->height != rhs->height) {
    return false;
  }
  // width
  if (lhs->width != rhs->width) {
    return false;
  }
  // image
  if (!rosidl_runtime_c__uint8__Sequence__are_equal(
      &(lhs->image), &(rhs->image)))
  {
    return false;
  }
  // depth
  if (!rosidl_runtime_c__uint16__Sequence__are_equal(
      &(lhs->depth), &(rhs->depth)))
  {
    return false;
  }
  return true;
}

bool
gaussian_splatting_interface__msg__SynchedData__copy(
  const gaussian_splatting_interface__msg__SynchedData * input,
  gaussian_splatting_interface__msg__SynchedData * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // pose
  if (!geometry_msgs__msg__Pose__copy(
      &(input->pose), &(output->pose)))
  {
    return false;
  }
  // cam_matrix
  for (size_t i = 0; i < 9; ++i) {
    output->cam_matrix[i] = input->cam_matrix[i];
  }
  // dist_coeffs
  for (size_t i = 0; i < 5; ++i) {
    output->dist_coeffs[i] = input->dist_coeffs[i];
  }
  // height
  output->height = input->height;
  // width
  output->width = input->width;
  // image
  if (!rosidl_runtime_c__uint8__Sequence__copy(
      &(input->image), &(output->image)))
  {
    return false;
  }
  // depth
  if (!rosidl_runtime_c__uint16__Sequence__copy(
      &(input->depth), &(output->depth)))
  {
    return false;
  }
  return true;
}

gaussian_splatting_interface__msg__SynchedData *
gaussian_splatting_interface__msg__SynchedData__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  gaussian_splatting_interface__msg__SynchedData * msg = (gaussian_splatting_interface__msg__SynchedData *)allocator.allocate(sizeof(gaussian_splatting_interface__msg__SynchedData), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(gaussian_splatting_interface__msg__SynchedData));
  bool success = gaussian_splatting_interface__msg__SynchedData__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
gaussian_splatting_interface__msg__SynchedData__destroy(gaussian_splatting_interface__msg__SynchedData * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    gaussian_splatting_interface__msg__SynchedData__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
gaussian_splatting_interface__msg__SynchedData__Sequence__init(gaussian_splatting_interface__msg__SynchedData__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  gaussian_splatting_interface__msg__SynchedData * data = NULL;

  if (size) {
    data = (gaussian_splatting_interface__msg__SynchedData *)allocator.zero_allocate(size, sizeof(gaussian_splatting_interface__msg__SynchedData), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = gaussian_splatting_interface__msg__SynchedData__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        gaussian_splatting_interface__msg__SynchedData__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
gaussian_splatting_interface__msg__SynchedData__Sequence__fini(gaussian_splatting_interface__msg__SynchedData__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      gaussian_splatting_interface__msg__SynchedData__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

gaussian_splatting_interface__msg__SynchedData__Sequence *
gaussian_splatting_interface__msg__SynchedData__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  gaussian_splatting_interface__msg__SynchedData__Sequence * array = (gaussian_splatting_interface__msg__SynchedData__Sequence *)allocator.allocate(sizeof(gaussian_splatting_interface__msg__SynchedData__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = gaussian_splatting_interface__msg__SynchedData__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
gaussian_splatting_interface__msg__SynchedData__Sequence__destroy(gaussian_splatting_interface__msg__SynchedData__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    gaussian_splatting_interface__msg__SynchedData__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
gaussian_splatting_interface__msg__SynchedData__Sequence__are_equal(const gaussian_splatting_interface__msg__SynchedData__Sequence * lhs, const gaussian_splatting_interface__msg__SynchedData__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!gaussian_splatting_interface__msg__SynchedData__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
gaussian_splatting_interface__msg__SynchedData__Sequence__copy(
  const gaussian_splatting_interface__msg__SynchedData__Sequence * input,
  gaussian_splatting_interface__msg__SynchedData__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(gaussian_splatting_interface__msg__SynchedData);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    gaussian_splatting_interface__msg__SynchedData * data =
      (gaussian_splatting_interface__msg__SynchedData *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!gaussian_splatting_interface__msg__SynchedData__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          gaussian_splatting_interface__msg__SynchedData__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!gaussian_splatting_interface__msg__SynchedData__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
