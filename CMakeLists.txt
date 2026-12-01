cmake_minimum_required(VERSION 3.16)
project(WatchTower)

file(GLOB_RECURSE WT_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp)

add_library(WT STATIC ${WT_SOURCES})

target_include_directories(WT
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Source
)

if(USE_DX)
    file(GLOB SDK_VERSIONS "C:/Program Files (x86)/Windows Kits/10/Include/*")
    list(SORT SDK_VERSIONS ORDER DESCENDING)
    list(GET SDK_VERSIONS 0 LATEST_SDK)
    get_filename_component(SDK_VERSION ${LATEST_SDK} NAME)
    message(STATUS "Using Windows SDK: ${SDK_VERSION}")

    find_path(D3D11_INCLUDE_DIR d3d11.h
        PATHS "C:/Program Files (x86)/Windows Kits/10/Include/${SDK_VERSION}/um"
              "C:/Program Files (x86)/Windows Kits/10/Include/${SDK_VERSION}/shared"
        PATH_SUFFIXES um shared
        REQUIRED
    )
    find_library(D3D11_LIBRARY d3d11.lib
        PATHS "C:/Program Files (x86)/Windows Kits/10/Lib/${SDK_VERSION}/um/x64"
        REQUIRED
    )
    find_library(DXGI_LIBRARY dxgi.lib
        PATHS "C:/Program Files (x86)/Windows Kits/10/Lib/${SDK_VERSION}/um/x64"
        REQUIRED
    )

    set(PLATFORM_LIBS ${D3D11_LIBRARY} ${DXGI_LIBRARY} d3dcompiler dxguid)
elseif(USE_GL)
    if(WIN32)
        set(PLATFORM_LIBS opengl32 gdi32 user32 kernel32)
    elseif(UNIX AND NOT APPLE)
        find_package(OpenGL REQUIRED)
        set(PLATFORM_LIBS ${OPENGL_LIBRARIES} pthread dl)
    endif()
endif()

target_link_libraries(
    WT PRIVATE 
    ${PLATFORM_LIBS}
)

target_compile_definitions(WT PRIVATE
    $<$<CONFIG:Debug>:_DEBUG>
    $<$<CONFIG:Release>:NDEBUG>
    $<$<CONFIG:RelWithDebInfo>:NDEBUG>
    $<$<CONFIG:MinSizeRel>:NDEBUG>
)

if(USE_DX)
    target_compile_definitions(WT PRIVATE _DX)
elseif(USE_GL)
    target_compile_definitions(WT PRIVATE _GL)
endif()