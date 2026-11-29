cmake_minimum_required(VERSION 3.20)
project(CdsPricer CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_path(QUANTLIB_INCLUDE_DIR ql/quantlib.hpp REQUIRED)
find_path(BOOST_INCLUDE_DIR boost/shared_ptr.hpp REQUIRED)
find_library(QUANTLIB_LIBRARY QuantLib REQUIRED)
find_path(HTTPLIB_INCLUDE_DIR httplib.h REQUIRED)
find_path(JSON_INCLUDE_DIR nlohmann/json.hpp REQUIRED)

add_library(cds_core core/OisCurve.cpp core/CdsCurve.cpp core/CdsValuation.cpp core/CdsPricer.cpp)
target_include_directories(cds_core PUBLIC core ${QUANTLIB_INCLUDE_DIR} ${BOOST_INCLUDE_DIR})
target_link_libraries(cds_core PUBLIC ${QUANTLIB_LIBRARY})

add_executable(cds_pricer server/main.cpp server/PricingServer.cpp)
target_compile_definitions(cds_pricer PRIVATE FRONTEND_DIRECTORY="${CMAKE_SOURCE_DIR}/frontend")
target_include_directories(cds_pricer PRIVATE ${HTTPLIB_INCLUDE_DIR} ${JSON_INCLUDE_DIR})
target_link_libraries(cds_pricer PRIVATE cds_core)

