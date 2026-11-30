cmake_minimum_required(VERSION 3.20)
project(CdsPricer CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_path(QUANTLIB_INCLUDE_DIR ql/quantlib.hpp REQUIRED)
find_path(BOOST_INCLUDE_DIR boost/shared_ptr.hpp REQUIRED)
find_library(QUANTLIB_LIBRARY QuantLib REQUIRED)
find_path(HTTPLIB_INCLUDE_DIR httplib.h REQUIRED)
find_path(JSON_INCLUDE_DIR nlohmann/json.hpp REQUIRED)

add_library(project_settings INTERFACE)
target_include_directories(project_settings INTERFACE core server)
target_include_directories(project_settings SYSTEM INTERFACE ${QUANTLIB_INCLUDE_DIR} ${BOOST_INCLUDE_DIR}
                           ${HTTPLIB_INCLUDE_DIR} ${JSON_INCLUDE_DIR})
target_compile_options(project_settings INTERFACE -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Werror)
# GCC's -Wshadow also flags constructor parameters named like members; -Wshadow=local matches Clang's behaviour.
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(project_settings INTERFACE -Wshadow=local)
else()
    target_compile_options(project_settings INTERFACE -Wshadow)
endif()
include(CheckCXXCompilerFlag)
check_cxx_compiler_flag(-Wmissing-designated-field-initializers HAS_MISSING_DESIGNATED_FIELD_INITIALIZERS_WARNING)
if(HAS_MISSING_DESIGNATED_FIELD_INITIALIZERS_WARNING)
    target_compile_options(project_settings INTERFACE -Wmissing-designated-field-initializers)
endif()
target_link_libraries(project_settings INTERFACE ${QUANTLIB_LIBRARY})
if(WIN32)
    # cpp-httplib requires Windows 10 APIs and Winsock.
    target_compile_definitions(project_settings INTERFACE _WIN32_WINNT=0x0A00)
    target_link_libraries(project_settings INTERFACE ws2_32)
endif()

add_executable(cds_pricer server/main.cpp)
target_compile_definitions(cds_pricer PRIVATE FRONTEND_DIRECTORY="${CMAKE_SOURCE_DIR}/frontend")
target_link_libraries(cds_pricer PRIVATE project_settings)

enable_testing()
add_executable(cds_pricer_tests tests/main.cpp)
target_link_libraries(cds_pricer_tests PRIVATE project_settings)
add_test(NAME cds_pricer_tests COMMAND cds_pricer_tests)
