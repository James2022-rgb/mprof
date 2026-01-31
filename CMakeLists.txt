cmake_minimum_required(VERSION 3.22)

# --------------------------------------------------------------------------------
# Public variables
#

set(MPROF_ENABLE_TRACY ON)

# --------------------------------------------------------------------------------
# Internal variables
#

set(TARGET_NAME "mprof")
set(SRC_DIR "src")

# --------------------------------------------------------------------------------
# Project
#

project(${TARGET_NAME}
  VERSION 0.1.0.0
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)
if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror=thread-safety")
endif()

add_library(${TARGET_NAME} STATIC)
target_compile_features(${TARGET_NAME} PRIVATE cxx_std_23)

if(MSVC)
  target_compile_options(${TARGET_NAME} PRIVATE /W4)
else()
  target_compile_options(${TARGET_NAME} PRIVATE -Wall -Wextra -Werror)
endif()

# --------------------------------------------------------------------------------
# Thirdparty
#

if(MPROF_ENABLE_TRACY)
  option (TRACY_ENABLE " " ON )
  option (TRACY_ON_DEMAND " " ON )
  add_subdirectory("thirdparty/tracy")
endif()

#
#
#

if(MPROF_ENABLE_TRACY)
  target_compile_definitions(${TARGET_NAME} PUBLIC MPROF_ENABLE_TRACY=1)
else()
  target_compile_definitions(${TARGET_NAME} PUBLIC MPROF_ENABLE_TRACY=0)
endif()

set(HEADERS_MPROF_PUBLIC_DIR "${SRC_DIR}/${PROJECT_NAME}/public")
set(HEADERS_MPROF_PUBLIC
  ${HEADERS_MPROF_PUBLIC_DIR}/mprof.h
  ${HEADERS_MPROF_PUBLIC_DIR}/tracy.h
  ${HEADERS_MPROF_PUBLIC_DIR}/tracy-tsa.h
)
source_group("Public" FILES ${HEADERS_MPROF_PUBLIC})

set(SOURCES_MPROF_PRIVATE_DIR "${SRC_DIR}/${PROJECT_NAME}/private")
set(SOURCES_MPROF_PRIVATE
  ${SOURCES_MPROF_PRIVATE_DIR}/mprof.cpp
)
source_group("Private" FILES ${SOURCES_MPROF_PRIVATE})

set(SOURCES
  ${SOURCES_MPROF_PRIVATE}
)

set(HEADERS
  ${HEADERS_MPROF_PUBLIC}
)

target_sources(${TARGET_NAME} PRIVATE ${SOURCES})
target_sources(${TARGET_NAME} PRIVATE ${HEADERS})

target_include_directories(${TARGET_NAME} PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${SOURCES_MPROF_PRIVATE_DIR}
)

target_include_directories(${TARGET_NAME} PUBLIC
  ${SRC_DIR}
)

target_link_libraries(${TARGET_NAME} PRIVATE
  mbase
)

if(MPROF_ENABLE_TRACY)
  target_link_libraries(${TARGET_NAME} PUBLIC
    Tracy::TracyClient
  )
endif()
