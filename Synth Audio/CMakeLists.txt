cmake_minimum_required(VERSION 3.30)
project(64940)

set(CMAKE_CXX_STANDARD 23)

# define the location of the header files
include_directories(
		"."
		"libraries/imgui/backends"
        "libraries/imgui"
        "libraries/sdl/include"
		"libraries/portaudio/include"
)
add_executable(64940 main.cpp
		interface/MainWindow.cpp
		audio/Oscillator.cpp
		audio/Envelope.cpp
		audio/Filter.cpp
		audio/AudioGenerator.cpp
        ./libraries/imgui/imgui.cpp
        ./libraries/imgui/imgui_demo.cpp
        ./libraries/imgui/imgui_draw.cpp
        ./libraries/imgui/imgui_widgets.cpp
        ./libraries/imgui/imgui_tables.cpp
        ./libraries/imgui/backends/imgui_impl_sdl3.cpp
        ./libraries/imgui/backends/imgui_impl_sdlrenderer3.cpp)
		
if (APPLE)
    target_link_libraries(64940 PRIVATE
            "${CMAKE_SOURCE_DIR}/libraries/sdl/lib/macos/SDL3.framework"
            "-framework CoreFoundation"
			"-framework CoreFoundation"
			"-framework AudioToolbox"
			"-framework CoreAudio"
			"-framework Carbon"
			"${CMAKE_SOURCE_DIR}/libraries/portaudio/lib/macos/libportaudio.dylib")
elseif (WIN32)
    target_link_libraries(64940 PRIVATE
            "${CMAKE_SOURCE_DIR}/libraries/sdl/lib/win32/sdl3.dll"
			"${CMAKE_SOURCE_DIR}/libraries/portaudio/lib/win32/portaudio_x64.dll"
    )
    # post-build command to copy the DLLs
    add_custom_command(TARGET 64940 POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/libraries/sdl/lib/win32/sdl3.dll"
			"${CMAKE_CURRENT_SOURCE_DIR}/libraries/portaudio/lib/win32/portaudio_x64.dll"
            "$<TARGET_FILE_DIR:64940>"
    )
elseif (UNIX)
    target_link_libraries(64940 PRIVATE
            "-ldl"
            "-ljack"
            "${CMAKE_SOURCE_DIR}/libraries/sdl/lib/linux-x86_64/libSDL3.a"
			"${CMAKE_SOURCE_DIR}/libraries/portaudio/lib/linux-x86_64/libportaudio.a"
    )
endif ()



