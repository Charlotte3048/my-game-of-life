add_executable(GolTests GolTests.cpp)
target_link_libraries(GolTests PUBLIC GameOfLifeLib Catch2 Catch2::Catch2WithMain)
# Copy test/data directory to the build/bin directory
file(COPY ${CMAKE_SOURCE_DIR}/test/data DESTINATION ${CMAKE_BINARY_DIR}/bin)