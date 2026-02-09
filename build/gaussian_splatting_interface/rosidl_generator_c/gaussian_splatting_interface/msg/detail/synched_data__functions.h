// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from gaussian_splatting_interface:msg/SynchedData.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "gaussian_splatting_interface/msg/synched_data.h"


#ifndef GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__FUNCTIONS_H_
#define GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/action_type_support_struct.h"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_runtime_c/service_type_support_struct.h"
#include "rosidl_runtime_c/type_description/type_description__struct.h"
#include "rosidl_runtime_c/type_description/type_source__struct.h"
#include "rosidl_runtime_c/type_hash.h"
#include "rosidl_runtime_c/visibility_control.h"
#include "gaussian_splatting_interface/msg/rosidl_generator_c__visibility_control.h"

#include "gaussian_splatting_interface/msg/detail/synched_data__struct.h"

/// Initialize msg/SynchedData message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * gaussian_splatting_interface__msg__SynchedData
 * )) before or use
 * gaussian_splatting_interface__msg__SynchedData__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
bool
gaussian_splatting_interface__msg__SynchedData__init(gaussian_splatting_interface__msg__SynchedData * msg);

/// Finalize msg/SynchedData message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
void
gaussian_splatting_interface__msg__SynchedData__fini(gaussian_splatting_interface__msg__SynchedData * msg);

/// Create msg/SynchedData message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * gaussian_splatting_interface__msg__SynchedData__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
gaussian_splatting_interface__msg__SynchedData *
gaussian_splatting_interface__msg__SynchedData__create(void);

/// Destroy msg/SynchedData message.
/**
 * It calls
 * gaussian_splatting_interface__msg__SynchedData__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
void
gaussian_splatting_interface__msg__SynchedData__destroy(gaussian_splatting_interface__msg__SynchedData * msg);

/// Check for msg/SynchedData message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
bool
gaussian_splatting_interface__msg__SynchedData__are_equal(const gaussian_splatting_interface__msg__SynchedData * lhs, const gaussian_splatting_interface__msg__SynchedData * rhs);

/// Copy a msg/SynchedData message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
bool
gaussian_splatting_interface__msg__SynchedData__copy(
  const gaussian_splatting_interface__msg__SynchedData * input,
  gaussian_splatting_interface__msg__SynchedData * output);

/// Retrieve pointer to the hash of the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
const rosidl_type_hash_t *
gaussian_splatting_interface__msg__SynchedData__get_type_hash(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
const rosidl_runtime_c__type_description__TypeDescription *
gaussian_splatting_interface__msg__SynchedData__get_type_description(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the single raw source text that defined this type.
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
const rosidl_runtime_c__type_description__TypeSource *
gaussian_splatting_interface__msg__SynchedData__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the recursive raw sources that defined the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
const rosidl_runtime_c__type_description__TypeSource__Sequence *
gaussian_splatting_interface__msg__SynchedData__get_type_description_sources(
  const rosidl_message_type_support_t * type_support);

/// Initialize array of msg/SynchedData messages.
/**
 * It allocates the memory for the number of elements and calls
 * gaussian_splatting_interface__msg__SynchedData__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
bool
gaussian_splatting_interface__msg__SynchedData__Sequence__init(gaussian_splatting_interface__msg__SynchedData__Sequence * array, size_t size);

/// Finalize array of msg/SynchedData messages.
/**
 * It calls
 * gaussian_splatting_interface__msg__SynchedData__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
void
gaussian_splatting_interface__msg__SynchedData__Sequence__fini(gaussian_splatting_interface__msg__SynchedData__Sequence * array);

/// Create array of msg/SynchedData messages.
/**
 * It allocates the memory for the array and calls
 * gaussian_splatting_interface__msg__SynchedData__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
gaussian_splatting_interface__msg__SynchedData__Sequence *
gaussian_splatting_interface__msg__SynchedData__Sequence__create(size_t size);

/// Destroy array of msg/SynchedData messages.
/**
 * It calls
 * gaussian_splatting_interface__msg__SynchedData__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
void
gaussian_splatting_interface__msg__SynchedData__Sequence__destroy(gaussian_splatting_interface__msg__SynchedData__Sequence * array);

/// Check for msg/SynchedData message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
bool
gaussian_splatting_interface__msg__SynchedData__Sequence__are_equal(const gaussian_splatting_interface__msg__SynchedData__Sequence * lhs, const gaussian_splatting_interface__msg__SynchedData__Sequence * rhs);

/// Copy an array of msg/SynchedData messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_gaussian_splatting_interface
bool
gaussian_splatting_interface__msg__SynchedData__Sequence__copy(
  const gaussian_splatting_interface__msg__SynchedData__Sequence * input,
  gaussian_splatting_interface__msg__SynchedData__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // GAUSSIAN_SPLATTING_INTERFACE__MSG__DETAIL__SYNCHED_DATA__FUNCTIONS_H_
