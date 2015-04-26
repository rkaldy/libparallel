include(ProcessorCount)
ProcessorCount(PROCESSOR_COUNT)
add_definitions(-DPROCESSOR_COUNT=${PROCESSOR_COUNT})

include_directories(..)
execute_process(COMMAND ./make-tests OUTPUT_FILE ${CMAKE_CURRENT_BINARY_DIR}/all_tests.c WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
add_executable(utest parallel_test.c CuTest.c ${CMAKE_CURRENT_BINARY_DIR}/all_tests.c) 
target_link_libraries(utest parallel pthread)
add_test(utest utest)
