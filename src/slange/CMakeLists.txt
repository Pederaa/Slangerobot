cmake_minimum_required(VERSION 3.20)
project(slange)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(trajectory_msgs REQUIRED)
find_package(custom_rosmessages REQUIRED) 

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

install(DIRECTORY
  launch urdf rviz worlds parameters
  DESTINATION share/${PROJECT_NAME}/
)

# add_executable(minimal_publisher src/minimal_publisher.cpp)
# add_executable(minimal_subscriber src/minimal_subscriber.cpp)
add_executable(state_publisher src/state_publisher.cpp)
add_executable(joint_reference_generator src/joint_reference_generator.cpp)
add_executable(shape_curve_manager src/shape_curve_manager.cpp)

# ament_target_dependencies(minimal_publisher rclcpp geometry_msgs sensor_msgs tf2_ros tf2_geometry_msgs)
# ament_target_dependencies(minimal_subscriber rclcpp geometry_msgs sensor_msgs tf2_ros tf2_geometry_msgs)
ament_target_dependencies(state_publisher rclcpp geometry_msgs sensor_msgs tf2_ros tf2_geometry_msgs trajectory_msgs)
ament_target_dependencies(joint_reference_generator rclcpp geometry_msgs sensor_msgs tf2_ros tf2_geometry_msgs trajectory_msgs custom_rosmessages)
ament_target_dependencies(shape_curve_manager rclcpp geometry_msgs sensor_msgs tf2_ros tf2_geometry_msgs trajectory_msgs std_msgs custom_rosmessages)

target_include_directories(state_publisher PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(joint_reference_generator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(shape_curve_manager PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

install (TARGETS
  joint_reference_generator
  state_publisher
  shape_curve_manager
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
