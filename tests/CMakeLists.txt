cmake_minimum_required(VERSION 3.14)
project(search_engine_tests CXX)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/609281088cfefc76f9d0ce82e1ff6c30cc3591e5.zip
)

if(WIN32 AND NOT MSVC)
    set(gtest_disable_pthreads ON CACHE BOOL "" FORCE)
endif()

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Собираем исполняемый файл тестов из двух ваших файлов
add_executable(search_engine_tests index_tests.cpp server_tests.cpp)

# Подключаем папки заголовков
target_include_directories(search_engine_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include)
target_include_directories(search_engine_tests PRIVATE ${gtest_SOURCE_DIR}/include)

# Линкуем с бэкендом приложения и библиотекой GTest
target_link_libraries(search_engine_tests PRIVATE engine_backend gtest_main)

include(GoogleTest)
gtest_discover_tests(search_engine_tests)