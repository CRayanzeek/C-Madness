cmake_minimum_required(VERSION 3.10.0)
project(Video-to-ascii VERSION 0.1.0 LANGUAGES C CXX)



include(CTest)
enable_testing()

find_package( OpenCV REQUIRED )
message(STATUS "OpenCV include dirs: ${OpenCV_INCLUDE_DIRS}")
message(STATUS "OpenCV libraries: ${OpenCV_LIBS}")

include_directories( ${OpenCV_INCLUDE_DIRS})

add_executable(Video-to-ascii main.cpp)

target_include_directories(Video-to-ascii PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(Video-to-ascii PRIVATE ${OpenCV_LIBS})

set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(Cpack)


