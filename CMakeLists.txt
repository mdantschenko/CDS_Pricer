cmake_minimum_required(VERSION 3.20)
project(CdsPricer CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_path(QUANTLIB_INCLUDE_DIR ql/quantlib.hpp REQUIRED)
find_path(BOOST_INCLUDE_DIR boost/shared_ptr.hpp REQUIRED)
find_library(QUANTLIB_LIBRARY QuantLib REQUIRED)

add_library(cds_core core/OisCurve.cpp core/CdsCurve.cpp core/CdsValuation.cpp core/CdsPricer.cpp)
target_include_directories(cds_core PUBLIC core ${QUANTLIB_INCLUDE_DIR} ${BOOST_INCLUDE_DIR})
target_link_libraries(cds_core PUBLIC ${QUANTLIB_LIBRARY})

add_executable(cds_pricer server/main.cpp)
target_link_libraries(cds_pricer PRIVATE cds_core)

