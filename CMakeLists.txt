cmake_minimum_required(VERSION 3.10.0)
project(try-draw-window VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 26)


add_executable(try-draw-window src/try-draw-window.cpp)
target_compile_definitions(try-draw-window PUBLIC UNICODE)
target_compile_features(try-draw-window PUBLIC cxx_std_23)

# .manifest just works
add_executable(try-gdi WIN32
    src/try-gdi.cpp
    # src/try-gdi.manifest
)
target_compile_definitions(try-gdi PUBLIC UNICODE)
target_compile_features(try-gdi PUBLIC cxx_std_23)
target_precompile_headers(try-gdi PUBLIC
    <format>
    <string>
    <ranges>
    <print>
)

add_executable(try-d2d WIN32
    src/try-d2d.cpp
    src/try-d2d.rc
    # src/try-d2d.manifest
)
target_compile_definitions(try-d2d PUBLIC UNICODE)
target_compile_features(try-d2d PUBLIC cxx_std_23)
target_link_libraries(try-d2d PUBLIC d2d1.lib dwrite.lib windowscodecs.lib dxgi.lib d3d10_1.lib)
target_precompile_headers(try-d2d PUBLIC
    <format>
    <string>
    <ranges>
    <print>
)

add_executable(try-gdi-2 WIN32 src/try-gdi-2.cpp)
target_compile_definitions(try-gdi-2 PUBLIC UNICODE)
target_compile_features(try-gdi-2 PUBLIC cxx_std_23)
target_link_libraries(try-gdi-2 PUBLIC Gdiplus)

add_executable(try-output-sound src/try-output-sound.cpp)
target_compile_definitions(try-output-sound PUBLIC UNICODE)
target_link_libraries(try-output-sound PUBLIC Winmm)
target_compile_features(try-output-sound PUBLIC cxx_std_23)

add_executable(try-waveout-double src/try-waveout-double.cpp)
target_compile_definitions(try-waveout-double PUBLIC UNICODE)
target_link_libraries(try-waveout-double PUBLIC Winmm)
target_compile_features(try-waveout-double PUBLIC cxx_std_23)

add_executable(try-tray WIN32 src/try-tray/try-tray.cpp src/try-tray/try-tray.rc)
target_compile_definitions(try-tray PUBLIC UNICODE)
# target_link_libraries(try-tray PUBLIC Winmm)
target_compile_features(try-tray PUBLIC cxx_std_23)

add_executable(try-dwm src/try-dwm.cpp)
target_compile_definitions(try-dwm PUBLIC UNICODE)
target_compile_features(try-dwm PUBLIC cxx_std_23)

add_executable(example-whitflash WIN32 src/example-whitflash.cpp)
target_compile_definitions(example-whitflash PUBLIC UNICODE)
# target_link_libraries(example-whitflash PUBLIC Winmm)
target_compile_features(example-whitflash PUBLIC cxx_std_23)

add_executable(try-create-perfect-dark-windows WIN32 src/try-create-perfect-dark-windows.cpp
    src/demo.manifest
)
target_compile_definitions(try-create-perfect-dark-windows PUBLIC UNICODE)
# target_link_libraries(try-create-perfect-dark-windows PUBLIC Winmm)
target_compile_features(try-create-perfect-dark-windows PUBLIC cxx_std_23)

add_executable(try-ffmpeg src/try-ffmpeg.cpp)
target_compile_definitions(try-ffmpeg PUBLIC UNICODE)
target_link_libraries(try-ffmpeg PUBLIC
    Winmm
    avcodec
    avformat
    avutil
    swresample
)
target_compile_features(try-ffmpeg PUBLIC cxx_std_23)
target_link_directories(try-ffmpeg PUBLIC D:/usr/ffmpeg_git_master_shared/bin)
target_include_directories(try-ffmpeg PUBLIC D:/usr/ffmpeg_git_master_shared/include)
target_precompile_headers(try-ffmpeg PUBLIC
    <print>
)
# copy dlls
file(GLOB ffmpeg_shared_libraries D:/usr/ffmpeg_git_master_shared/bin/*dll)
add_custom_command(TARGET try-ffmpeg POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
    ${ffmpeg_shared_libraries}
    $<TARGET_FILE_DIR:try-ffmpeg> # Destination: directory of MyApp executable
)



add_executable(try-nvapi src/try-nvapi/try-nvapi.cpp src/try-nvapi/nvapi.cpp)
target_compile_definitions(try-nvapi PUBLIC UNICODE)
target_include_directories(try-nvapi PUBLIC src/try-nvapi)
# target_link_libraries(try-nvapi PUBLIC Winmm)
target_compile_features(try-nvapi PUBLIC cxx_std_23)
target_precompile_headers(try-nvapi PUBLIC
    <print>
)

add_executable(turn-off-colorful-rgb WIN32 src/try-nvapi/turn-off-colorful-rgb.cpp src/try-nvapi/nvapi.cpp)
target_compile_definitions(turn-off-colorful-rgb PUBLIC UNICODE)
target_include_directories(turn-off-colorful-rgb PUBLIC src/try-nvapi)
# target_link_libraries(turn-off-colorful-rgb PUBLIC Winmm)
target_compile_features(turn-off-colorful-rgb PUBLIC cxx_std_23)
target_precompile_headers(turn-off-colorful-rgb PUBLIC
    <print>
)