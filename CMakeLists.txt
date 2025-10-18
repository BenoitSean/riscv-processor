cmake_minimum_required(VERSION 3.15)
project(risc5 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  cpptrace
  GIT_REPOSITORY https://github.com/jeremy-rifkin/cpptrace.git
  GIT_TAG        v1.0.4 # <HASH or TAG>
)
FetchContent_MakeAvailable(cpptrace)
FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt
  GIT_TAG        e69e5f977d458f2650bb346dadf2ad30c5320281) # 10.2.1
FetchContent_MakeAvailable(fmt)




# Add source files here
file(GLOB MY_LIBRARY_SOURCES "src/*.cpp" "src/*.cxx")
file(GLOB INSTRUCTION_SOURCES "src/Instructions/*.cpp" "src/Instructions/*.cxx")
add_library(MyLibrary ${MY_LIBRARY_SOURCES} ${INSTRUCTION_SOURCES})
target_link_libraries(MyLibrary cpptrace::cpptrace)
target_link_libraries(MyLibrary fmt::fmt)
add_executable(main test/logPriority_test.cpp)

 file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/include")

add_custom_command(
  OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/include/enumsToString.hpp
  COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/scripts/enumToString.py
  ARGS -i ${CMAKE_CURRENT_SOURCE_DIR}/src/enums.hpp -o ${CMAKE_CURRENT_BINARY_DIR}/include/enumsToString.hpp
  DEPENDS ${SOURCE_FILES} ${CMAKE_CURRENT_SOURCE_DIR}/scripts/enumToString.py
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)

add_custom_target(gen_files
    DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/include/enumsToString.hpp"
)

include_directories(${CMAKE_CURRENT_BINARY_DIR}/include/)
add_dependencies(MyLibrary gen_files)

target_include_directories(MyLibrary PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_include_directories(MyLibrary PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/include/)
target_include_directories(MyLibrary PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/Instructions)


# Include directories
target_include_directories(main PRIVATE include)

# Example: link libraries if needed
target_link_libraries(main PRIVATE MyLibrary)

# enable testing functionality
enable_testing()

file(GLOB TEST_SRC "test/*.cpp" "test/*.cxx")

foreach(testsrc ${TEST_SRC})
    get_filename_component(testname ${testsrc} NAME_WE)
    add_executable(${testname} ${testsrc})
    target_link_libraries(${testname} PRIVATE MyLibrary)
    target_include_directories(${testname} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_include_directories(${testname} PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/include/)
    target_include_directories(${testname} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/Instructions)
    add_test(NAME ${testname} COMMAND ${testname})
endforeach(testsrc ${TEST_SRC})