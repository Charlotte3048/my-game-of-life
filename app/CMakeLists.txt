add_executable(GolSimulator GolSimulator.cpp)
target_link_libraries(GolSimulator GameOfLifeLib)

#For MPI App
add_executable(GolStillLifeFinder GolStillLifeFinder.cpp)
target_link_libraries(GolStillLifeFinder GameOfLifeLib MPI::MPI_CXX)

# Build GolSimulatorMPI (with MPI)
add_executable(GolSimulatorMPI GolSimulatorMPI.cpp)
target_link_libraries(GolSimulatorMPI PRIVATE GameOfLifeLib MPI::MPI_CXX)
