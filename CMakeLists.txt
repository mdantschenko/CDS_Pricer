cmake_minimum_required(VERSION 3.20)
project(CdsPricer CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_path(QUANTLIB_INCLUDE_DIR ql/quantlib.hpp REQUIRED)
find_path(BOOST_INCLUDE_DIR boost/shared_ptr.hpp REQUIRED)
find_library(QUANTLIB_LIBRARY QuantLib REQUIRED)

add_executable(cds_pricer server/main.cpp)
target_include_directories(cds_pricer PRIVATE ${QUANTLIB_INCLUDE_DIR} ${BOOST_INCLUDE_DIR})
target_link_libraries(cds_pricer PRIVATE ${QUANTLIB_LIBRARY})
