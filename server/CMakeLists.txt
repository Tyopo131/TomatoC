include(FetchContent)
add_library(TomatoC_server src/main.cpp)
set(REPROC++ ON)
FetchContent_Declare(
    reproc
    GIT_REPOSITORY https://github.com/DaanDeMeyer/reproc
    GIT_TAG "v14.2.7"
)
FetchContent_MakeAvailable(reproc)
target_link_libraries(TomatoC_server PUBLIC reproc++)
target_compile_features(TomatoC_server PUBLIC cxx_std_23)
target_sources(TomatoC_server
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include/
        FILES
            include/tomatoc/server.hpp
)
