add_library(gta2_hal STATIC
    HalContext.cpp
    VfsFileSystem.cpp
    IniConfigBackend.cpp
    SDLWindowSystem.cpp
    SDLEventSystem.cpp
    SDLTimeSystem.cpp
    OpenGLRenderer.cpp
    SDL3GpuRenderer.cpp
    PaletteManager.cpp
    AudioContainerParser.cpp
    SDLAudioBackend.cpp
    AudioMixer3D.cpp
    VirtualTouchpad.cpp
    SDLInputBackend.cpp
    InputKeyMap.cpp
    FFmpegMoviePlayer.cpp
)

if(GTA2_IMGUI)
    target_sources(gta2_hal PRIVATE
        imgui_backends/imgui_impl_sdl2.cpp
        imgui_backends/imgui_impl_opengl3.cpp
        ImGuiDebugUi.cpp
        ImguiLogSink.cpp
        DevWindow.cpp
        SoundTab.cpp
    )
    target_include_directories(gta2_hal PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/imgui_backends)
    if(IMGUI_INCLUDE_DIRS)
        target_include_directories(gta2_hal PRIVATE ${IMGUI_INCLUDE_DIRS})
    endif()
    if(IMGUI_LIBRARIES)
        target_link_libraries(gta2_hal PRIVATE ${IMGUI_LIBRARIES})
    endif()
    target_compile_definitions(gta2_hal PRIVATE GTA2_IMGUI)
    # The Options GUI (Source/MenuOptionsGui.cpp, in gta2_core) uses the game's registry and
    # the HAL uses it back, so the two static libraries depend on each other.
    if(TARGET gta2_core)
        target_link_libraries(gta2_hal PRIVATE gta2_core)
    endif()
endif()

target_include_directories(gta2_hal PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(gta2_hal PUBLIC GTA2_MODERN_BUILD)

if(SDL2_LIBRARIES)
    target_link_libraries(gta2_hal PUBLIC ${SDL2_LIBRARIES})
    if(SDL2_LIBRARY_DIRS)
        target_link_directories(gta2_hal PUBLIC ${SDL2_LIBRARY_DIRS})
    endif()
    if(SDL2_INCLUDE_DIRS)
        target_include_directories(gta2_hal PUBLIC ${SDL2_INCLUDE_DIRS})
    endif()
elseif(TARGET SDL2::SDL2)
    target_link_libraries(gta2_hal PUBLIC SDL2::SDL2)
elseif(TARGET SDL3::SDL3)
    target_link_libraries(gta2_hal PUBLIC SDL3::SDL3)
endif()

# libav* (ffmpeg) backs the intro movie player. Optional: without it the movie
# player falls back to NullMoviePlayer.
find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(FFMPEG QUIET libavformat libavcodec libavutil libswscale libswresample)
endif()
if(FFMPEG_FOUND)
    target_include_directories(gta2_hal PUBLIC ${FFMPEG_INCLUDE_DIRS})
    target_link_directories(gta2_hal PUBLIC ${FFMPEG_LIBRARY_DIRS})
    target_link_libraries(gta2_hal PUBLIC ${FFMPEG_LIBRARIES})
    target_compile_definitions(gta2_hal PUBLIC GTA2_HAVE_FFMPEG=1)
    message(STATUS "GTA2: intro movie via ffmpeg (libavformat/libavcodec)")
else()
    message(STATUS "GTA2: ffmpeg not found, intro movie disabled")
endif()
