cmake_minimum_required(VERSION 3.30)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_MODULE_STD 1)
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD d0edc3af-4c50-42ea-a356-e2862fe7a444)

project(Cache LANGUAGES CXX)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_library(
	cache_lib
)


target_sources(cache_lib
  PUBLIC
    FILE_SET cxxmods TYPE CXX_MODULES FILES
      src/lirs.cppm
      src/otr.cppm
      src/cache.cppm
      src/cache_base.cppm
      src/cache_types.cppm
  PRIVATE
      src/lirs_impl.cpp
      src/otr_impl.cpp
)

target_include_directories(cache_lib
	PUBLIC src/
)

add_executable(
	cache
	src/main.cpp
)

target_link_libraries(cache
	PRIVATE cache_lib
)


enable_testing()

add_executable(
	cache_test
	tests/otr_tests.cpp
	tests/lirs_tests.cpp
)

target_include_directories(cache_test
	PUBLIC src/
)

target_link_libraries(cache_test 
	PRIVATE cache_lib m GTest::gtest_main)


include(GoogleTest)
gtest_discover_tests(cache_test)
