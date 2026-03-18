cmake_minimum_required(VERSION 3.20)
project(bitbot_efc)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Release)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=native")

# Compile DDS idl files
find_package(fastcdr REQUIRED)
find_package(fastrtps REQUIRED) 

# Generate DDS lib for each message in idl directory
set(EFC_DDS_SOURCES "")
set(EFC_DDS_INCLUDES "")
set(IDL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/idl")
file(GLOB IDLs "${IDL_DIR}/*")
foreach(SUBDIR ${IDLs})
  aux_source_directory(${SUBDIR} DDS_SOURCCES_SUBDIR)
  list(APPEND EFC_DDS_SOURCES ${DDS_SOURCCES_SUBDIR})
  list(APPEND EFC_DDS_INCLUDES ${SUBDIR})
endforeach()

add_library(efc_dds_lib
  ${EFC_DDS_SOURCES}
  ${EFC_DDS_INCLUDES}
)
target_link_libraries(efc_dds_lib fastrtps fastcdr)

# Bitbot EFC Library

set(BITBOT_DEPENDENCY_USE_PROXY TRUE)
set(BITBOT_DEPENDENCY_USE_LOCAL_FILE TRUE)
set(BITBOT_DEPENDENCY_LOCAL_FILE_PATH ${CMAKE_SOURCE_DIR}/dependencies)
include(dependencies/bitbot.cmake)
BitbotAddDependency(
  NAME           bitbot_kernel
  FILE_NAME      "bitbot_kernel-main.zip"
  FILE_PATH      ${BITBOT_DEPENDENCY_LOCAL_FILE_PATH}
  USE_LOCAL_FILE TRUE
)

find_package(yaml-cpp REQUIRED)
find_package(OpenCV REQUIRED)
include_directories(
  ${OPENCV_INCLUDE_DIRS}
  "/usr/include/eigen3"
)

aux_source_directory(${CMAKE_CURRENT_SOURCE_DIR}/src/device BITBOT_EFC_DEVICE_SRC)
aux_source_directory(${CMAKE_CURRENT_SOURCE_DIR}/src/bus BITBOT_EFC_BUS_SRC)
set(BITBOT_EFC_SRC
  ${BITBOT_EFC_DEVICE_SRC}
  ${BITBOT_EFC_BUS_SRC}
)

add_library(bitbot_efc ${BITBOT_EFC_SRC})
target_include_directories(bitbot_efc PUBLIC
  $<BUILD_INTERFACE:${THIRD_PARTY_INCLUDE}>
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
  ${IDL_DIR}
)
target_link_libraries(bitbot_efc
  BitbotKernel 
  efc_dds_lib
  ${OpenCV_LIBS}
)

# Bitbot main app
include(FetchContent)
FetchContent_Declare(
  ovinf
  GIT_REPOSITORY https://github.com/Dknt0/ovinf.git 
  GIT_TAG main
)
FetchContent_MakeAvailable(ovinf)

find_package(OpenVINO REQUIRED)
add_executable(main_app main.cc)
target_include_directories(main_app PUBLIC
  include
  ${OVINF_INCLUDED}
  ${OpenVINO_INCLUDE_DIRS}
)
target_link_libraries(main_app
  bitbot_efc
  ovinf
)

# Tests
set(BUILD_TEST ON)
if(BUILD_TEST)
  include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${IDL_DIR}
    ${OpenCV_INCLUDE_DIRS}
  )

  add_executable(pub_test src/test/pub_test.cc)
  target_link_libraries(pub_test efc_dds_lib)

  add_executable(sub_test src/test/sub_test.cc)
  target_link_libraries(sub_test efc_dds_lib)

  add_executable(ankle_test src/test/ankle_test.cc)
  target_link_libraries(ankle_test BitbotKernel)

  add_executable(image_publisher_test src/test/image_publisher_test.cc)
  target_link_libraries(image_publisher_test efc_dds_lib)

  add_executable(image_subscriber_test src/test/image_subscriber_test.cc)
  target_link_libraries(image_subscriber_test efc_dds_lib ${OpenCV_LIBS})
endif()
