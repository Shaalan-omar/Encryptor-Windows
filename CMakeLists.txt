cmake_minimum_required(VERSION 3.15)
project(usb_encryptor)

set(CMAKE_CXX_STANDARD 17)

# ✅ 1. Load vcpkg toolchain (only if not set via command line)
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "C:/dev/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
endif()

# ✅ 2. Target architecture
set(VCPKG_TARGET_TRIPLET "x64-windows")

# ✅ 3. Required packages
find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image CONFIG REQUIRED)  # ✅ Add this
find_package(imgui CONFIG REQUIRED)

# ✅ 4. Include directories
include_directories(
    include
    third_party/imgui
)

# ✅ 5. Source files
add_executable(usb_encryptor
    src/main.cpp
    src/gui.cpp
    src/gui_utils.cpp
    src/quote_utils.cpp
    src/hash_utils.cpp
    src/crypto_utils.cpp
    src/key_utils.cpp
    src/app_icon.rc

    # ImGui core
    third_party/imgui/imgui.cpp
    third_party/imgui/imgui_draw.cpp
    third_party/imgui/imgui_tables.cpp
    third_party/imgui/imgui_widgets.cpp
    third_party/imgui/imgui_demo.cpp

    # ImGui backends
    third_party/imgui/imgui_impl_sdl2.cpp
    third_party/imgui/imgui_impl_opengl3.cpp
)

# ✅ 6. Link libraries
target_link_libraries(usb_encryptor PRIVATE
    imgui::imgui
    SDL2::SDL2main
    SDL2::SDL2
    SDL2_image::SDL2_image        # ✅ add this line
    opengl32
    ${SODIUM_LIBRARY}
)

# ✅ 7. libsodium (manually linked)
find_library(SODIUM_LIBRARY NAMES sodium REQUIRED)
target_link_libraries(usb_encryptor PRIVATE ${SODIUM_LIBRARY})

# ✅ 8. Hide console for GUI
set_target_properties(usb_encryptor PROPERTIES WIN32_EXECUTABLE TRUE)
