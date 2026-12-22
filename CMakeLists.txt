cmake_minimum_required(VERSION 3.20)

project(SensorStorage VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(sensor_storage
    src/main.cpp
    src/Sensor.cpp
    src/MapStorage.cpp
    src/HashStorage.cpp
    src/StorageFactory.cpp
    src/StorageManager.cpp
    src/StorageDecorator.cpp
    src/Benchmark.cpp
)

target_include_directories(sensor_storage PRIVATE include)


enable_testing()

add_executable(test_decorator
    tests/test_decorator.cpp
    src/Sensor.cpp
    src/MapStorage.cpp
    src/StorageDecorator.cpp
)

target_include_directories(test_decorator PRIVATE include)

add_test(NAME DecoratorTest COMMAND test_decorator)

add_executable(test_storage
    tests/test_storage.cpp
    src/Sensor.cpp
    src/MapStorage.cpp
    src/HashStorage.cpp
    src/StorageFactory.cpp
    src/StorageManager.cpp
)

target_include_directories(test_storage PRIVATE include)

add_test(NAME StorageTests COMMAND test_storage)