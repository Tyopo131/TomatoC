set(CMAKE_CXX_SCAN_FOR_MODULES ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_executable(TomatoC_ConsoleClient src/main.cpp)
target_sources(TomatoC_ConsoleClient
    PRIVATE
    src/guiloader.cpp
    PRIVATE
    FILE_SET HEADERS
        BASE_DIRS include/
        FILES
        include/tomatoc/guiloader.hpp
)
FetchContent_Declare(
    argparse
    GIT_REPOSITORY https://github.com/p-ranav/argparse
    GIT_TAG v3.2
)
FetchContent_Declare(
    cmrc
    GIT_REPOSITORY https://github.com/vector-of-bool/cmrc
    GIT_TAG 952ffdd
)
find_package(PkgConfig)
pkg_check_modules(GTKMM REQUIRED IMPORTED_TARGET gtkmm-4.0)
FetchContent_MakeAvailable(argparse)
FetchContent_MakeAvailable(cmrc)
cmrc_add_resource_library(TomatoC_GUI gui/TomatoC.ui)
target_compile_features(TomatoC_ConsoleClient PRIVATE cxx_std_26)
target_link_libraries(TomatoC_ConsoleClient PRIVATE TomatoC_GUI TomatoC_server argparse::argparse PkgConfig::GTKMM)

