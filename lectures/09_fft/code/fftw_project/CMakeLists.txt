cmake_minimum_required(VERSION 3.10)
project(Example VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Set FFTW version and download URL
set(FFTW_VERSION "3.3.11")
set(FFTW_URL "http://www.fftw.org/fftw-${FFTW_VERSION}.tar.gz")

# Enable FetchContent to download and build FFTW
include(FetchContent)
FetchContent_Declare(
    fftw3
    URL ${FFTW_URL}
    URL_HASH SHA256=5630c24cdeb33b131612f7eb4b1a9934234754f9f388ff8617458d0be6f239a1
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(fftw3)

# Add the executable
add_executable(main src/main.cpp)
target_include_directories(main PRIVATE ${fftw3_SOURCE_DIR}/api)
target_link_libraries(main PRIVATE fftw3)
target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic)
# Add the executable
add_executable(main2d src/main2d.cpp)
target_include_directories(main2d PRIVATE ${fftw3_SOURCE_DIR}/api)
target_link_libraries(main2d PRIVATE fftw3)
target_compile_options(main2d PRIVATE -Wall -Wextra -Wpedantic)
# Add the executable
add_executable(poisson src/poisson2d.cpp)
target_include_directories(poisson PRIVATE ${fftw3_SOURCE_DIR}/api)
target_link_libraries(poisson PRIVATE fftw3)
target_compile_options(poisson PRIVATE -Wall -Wextra -Wpedantic)