cmake_minimum_required(VERSION 3.8)
project(gaus_splat_slam_cpp)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
#set(CMAKE_PREFIX_PATH "/opt/ros/jazzy/include" ${CMAKE_PREFIX_PATH}) ############################


if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -O2)
endif()

#set(OPENCV_BUILD_3RDPARTY_LIBS TRUE)
include_directories("/opt/ros/jazzy/include") ####################################
# find dependencies
find_package(ament_cmake REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

find_package(rclcpp REQUIRED)
find_package(Eigen3 REQUIRED)
#find_package(eigen3_cmake_module REQUIRED)
find_package(OpenCV REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2_eigen REQUIRED)


find_package(compressed_depth_image_transport REQUIRED)
find_package(compressed_image_transport REQUIRED)

find_package(realsense2_camera_msgs REQUIRED)
find_package(gaussian_splatting_interface REQUIRED)



add_executable(pose_estimator src/pose_estimator.cpp
                              src/custom_kalman.cpp)

add_executable(pose_estimator_TUM src/pose_estimator_TUM.cpp
                              src/custom_kalman.cpp)

add_executable(debug  src/debug.cpp
                      src/custom_kalman.cpp)

add_executable(example_pub src/example_pub.cpp)
add_executable(example_sub src/example_sub.cpp)


#message(STATUS "!!!!!!!!!!! Finding compressed_depth_image_transport: ${compressed_depth_image_transport_INCLUDE_DIRS}")


#ament_target_dependencies(pose_estimator rclcpp std_msgs sensor_msgs geometry_msgs realsense2_camera_msgs gaussian_splatting_interface Eigen3 eigen3_cmake_module tf2_eigen)
ament_target_dependencies(pose_estimator rclcpp std_msgs sensor_msgs geometry_msgs compressed_image_transport compressed_depth_image_transport realsense2_camera_msgs gaussian_splatting_interface Eigen3 tf2_eigen OpenCV cv_bridge)
ament_target_dependencies(pose_estimator_TUM rclcpp std_msgs sensor_msgs geometry_msgs compressed_image_transport compressed_depth_image_transport realsense2_camera_msgs gaussian_splatting_interface Eigen3 tf2_eigen OpenCV cv_bridge)
ament_target_dependencies(debug rclcpp std_msgs sensor_msgs geometry_msgs compressed_image_transport compressed_depth_image_transport realsense2_camera_msgs gaussian_splatting_interface Eigen3 tf2_eigen OpenCV cv_bridge)
ament_target_dependencies(example_pub rclcpp std_msgs)
ament_target_dependencies(example_sub rclcpp std_msgs)

# I don't fully understand why I have to link the library explicitly. It should be like the other ros libraries that work without that...
link_directories(/opt/ros/jazzy/lib) 
target_link_libraries(pose_estimator /opt/ros/jazzy/lib/libcompressed_depth_image_transport.so)
target_link_libraries(pose_estimator_TUM /opt/ros/jazzy/lib/libcompressed_depth_image_transport.so)


target_include_directories(pose_estimator PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
  PRIVATE 
  ${rclcpp_INCLUDE_DIRS})
target_compile_features(pose_estimator PUBLIC c_std_99 cxx_std_17)  # Require C99 and C++17


target_include_directories(pose_estimator_TUM PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
  PRIVATE 
  ${rclcpp_INCLUDE_DIRS})
target_compile_features(pose_estimator_TUM PUBLIC c_std_99 cxx_std_17)  # Require C99 and C++17

target_include_directories(debug PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
  PRIVATE 
  ${rclcpp_INCLUDE_DIRS})
target_compile_features(debug PUBLIC c_std_99 cxx_std_17)  # Require C99 and C++17


install(TARGETS pose_estimator pose_estimator_TUM example_pub example_sub debug
  DESTINATION lib/${PROJECT_NAME})

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
