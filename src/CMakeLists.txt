cmake_minimum_required(VERSION 3.14)
project(search_engine_app CXX)

# 1. СБОРКА БЭКЕНДА ДВИЖКА
set(ENGINE_SOURCES
    converter.cpp
    inverted_index.cpp
    server.cpp
)
add_library(engine_backend STATIC ${ENGINE_SOURCES})
target_include_directories(engine_backend PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)

# 2. СБОРКА ОСНОВНОГО ПРИЛОЖЕНИЯ
add_executable(search_engine_app main.cpp)
target_link_libraries(search_engine_app PRIVATE engine_backend)

# 3. ПОДКЛЮЧЕНИЕ GOOGLE TEST (Автономное скачивание архива)
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.zip
)

if(WIN32 AND NOT MSVC)
    set(gtest_disable_pthreads ON CACHE BOOL "" FORCE)
endif()

FetchContent_MakeAvailable(googletest)

# 4. СБОРКА ТЕСТОВ
add_executable(search_engine_tests 
    ../tests/index_tests.cpp 
    ../tests/server_tests.cpp
)

# Указываем тестам, где искать заголовки приложения и самого GTest
target_include_directories(search_engine_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include)
target_include_directories(search_engine_tests PRIVATE ${googletest_SOURCE_DIR}/googletest/include)

# Линкуем с бэкендом и библиотеками тестов
target_link_libraries(search_engine_tests PRIVATE engine_backend gtest gtest_main)