cmake_minimum_required(VERSION 3.11)

project(LuminaEngine)

set(3DS OFF CACHE BOOL "Build for 3DS")
set(SDL1_OVERRIDE OFF CACHE BOOL "Debug for SDL1")
set(LE32BIT OFF CACHE BOOL "Build for 32-bit")
set(LE_OLD_OSX OFF CACHE BOOL "Build for Snow Leopard")
set(LE_PPC_OSX OFF CACHE BOOL "Build for MacOS PPC/ Use MacPorts")
set(LE_DEBUG OFF CACHE BOOL "Build with In-Engine Debugging")
set(LE_WINXP OFF CACHE BOOL "Build for Windows XP")

# set(DREAMCAST OFF CACHE BOOL "Build for Sega Dreamcast")
set(GAMECUBE OFF CACHE BOOL "Build for Nintendo GameCube")

set(GAMECONSOLE OFF CACHE BOOL "Game Console Settings")

if (LE_DEBUG)
    add_definitions(-D__LEDEBUG__)
endif()

if(3DS)
    add_definitions(-D__3DS__)
    add_definitions(-DLIB_SDL1)
    add_definitions(-DGAMECONSOLE)
    set(GAMECONSOLE ON)
    set(ROMFS_DIR "${CMAKE_SOURCE_DIR}/assets")
endif()

if(GAMECUBE)
    add_definitions(-D__GC__)
    add_definitions(-DGAMECONSOLE)
    set(GAMECONSOLE ON)
    add_subdirectory(src_rwby/weiss_test)
endif()

if(PSP)
    add_definitions(-DGAMECONSOLE)
    set(GAMECONSOLE ON)
endif()

if(PS2)
    add_definitions(-DGAMECONSOLE)
    set(GAMECONSOLE ON)
    add_subdirectory(src_rwby/yang_test)
endif()

if(NXDK)
    add_definitions(-DGAMECONSOLE)
    set(GAMECONSOLE ON)
endif()

if(DREAMCAST)
    message("Building on Dreamcast")
    include(/opt/toolchains/dc/kos/utils/cmake/kallistios.cmake)
    add_definitions(-DGAMECONSOLE)
    set(GAMECONSOLE ON)
    set(ROMFS_DIR "${CMAKE_SOURCE_DIR}/assets")
endif()

if(SDL1_OVERRIDE)
    add_definitions(-DLIB_SDL1)
endif()

if(APPLE)
	if (LE_PPC_OSX)
		set(CMAKE_OSX_ARCHITECTURES "ppc")
		set(CMAKE_OSX_DEPLOYMENT_TARGET "10.4")
		set(LE_OLD_OSX ON)
    elseif(LE32BIT OR LE_OLD_OSX)
        set(CMAKE_OSX_ARCHITECTURES "x86_64")
        set(CMAKE_OSX_DEPLOYMENT_TARGET "10.6")
    else()
        set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64")
        set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0")
    endif()

    if (SDL1_OVERRIDE)
        set(SDL_LIBRARIES "/opt/local/lib")
        set(SDL_INCLUDE_DIRS "/opt/local/include/SDL")
	elseif (LE_PPC_OSX)
		link_directories(/opt/local/lib)
        set(SDL2_LIBRARIES SDL2)
        set(SDL2_IMAGE_LIBRARIES SDL2_image)
        set(SDL2_MIXER_LIBRARIES SDL2_mixer)

        # Include paths
        set(SDL2_INCLUDE_DIRS "/opt/local/include")
        set(SDL2_IMAGE_INCLUDE_DIRS "/opt/local/include/SDL2")
    elseif (LE_OLD_OSX)
        set(SDL2_LIBRARIES SDL2)
        set(SDL2_IMAGE_LIBRARIES SDL2_image)
        set(SDL2_MIXER_LIBRARIES SDL2_mixer)

        # Include paths
        link_directories(/opt/local/lib)
        set(SDL2_INCLUDE_DIRS "/opt/local/include")
        set(SDL2_IMAGE_INCLUDE_DIRS "/opt/local/include/SDL2")
        set(SDL2_MIXER_INCLUDE_DIRS "/opt/local/include/SDL2")
    else()
        set(SDL2_LIBRARIES "-framework SDL2")
        set(SDL2_IMAGE_LIBRARIES "-framework SDL2_image")
        set(SDL2_MIXER_LIBRARIES "-framework SDL2_mixer")

        set(SDL2_INCLUDE_DIRS "libs/macos/include")
    endif()

    if(NOT LE_OLD_OSX)
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -F${CMAKE_SOURCE_DIR}/libs/macos")
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -F${CMAKE_SOURCE_DIR}/libs/macos")
    endif()

    set(APP_ICON "${CMAKE_SOURCE_DIR}/pbp_assets/AppIcon.icns")
endif()

if (DREAMCAST)
    set(SDL2_LIBRARIES SDL2)
    set(SDL2_IMAGE_LIBRARIES SDL2_image)
    set(SDL2_MIXER_LIBRARIES SDL2_mixer)

    # Include paths
    set(SDL2_INCLUDE_DIRS "/opt/toolchains/dc/kos/addons/include/SDL2")
    set(SDL2_IMAGE_INCLUDE_DIRS "/opt/toolchains/dc/kos/addons/include/SDL2")
    set(SDL2_MIXER_INCLUDE_DIRS "/opt/toolchains/dc/kos/addons/include/SDL2")
endif()

if (WIN32 AND (NOT NXDK))
    if (LE32BIT)
        message("Windows 32-Bit")
        set(SDL2_DIR "${CMAKE_SOURCE_DIR}/libs/mingw/i686-w64-mingw32")
    else()
        message("Windows 64-bit")
        set(SDL2_DIR "${CMAKE_SOURCE_DIR}/libs/mingw/x86_64-w64-mingw32")
    endif()

    set(SDL2_INCLUDE_DIRS "${SDL2_DIR}/include")
    set(SDL2_IMAGE_INCLUDE_DIRS "${SDL2_DIR}/include")
    set(SDL2_MIXER_INCLUDE_DIRS "${SDL2_DIR}/include")

    set(SDL2_LIBRARIES
            "${SDL2_DIR}/lib/libSDL2main.a"
            "${SDL2_DIR}/lib/libSDL2.dll.a"
    )
    set(SDL2_IMAGE_LIBRARIES "${SDL2_DIR}/lib/libSDL2_image.dll.a")
    set(SDL2_MIXER_LIBRARIES "${SDL2_DIR}/lib/libSDL2_mixer.dll.a")

    set(APP_ICON_RC "${CMAKE_SOURCE_DIR}/pbp_assets/app.rc")
endif()

file (GLOB_RECURSE SOURCES "src/*.cpp")
file (GLOB LUA_SOURCES "libs/lua-5.5.0/src/*.c")
file (GLOB LUA_ASSETS "assets/*.lua")
file (GLOB PNG_ASSETS "assets/*.png")
file (GLOB OGG_ASSETS "assets/*.ogg")
file (GLOB WAV_ASSETS "assets/*.wav")
file (GLOB LMAP_ASSETS "assets/*.lmap")


add_executable(${PROJECT_NAME} ${SOURCES})

add_library(lua STATIC ${LUA_SOURCES})

target_include_directories(lua PUBLIC
     external/lua/src
)

#add_subdirectory(libs/lua-5.5.0)

#target_link_libraries(${PROJECT_NAME} PRIVATE lua::lib)

if (NOT (GAMECONSOLE))
    add_subdirectory(src_tools/lmap_compile)
    add_subdirectory(src_tools/lmap_info)
    #add_subdirectory(src_tools/lua_test)
    #add_subdirectory(src_tools/lftl_test)
    add_subdirectory(src_tools/rand_test)
else()
    target_compile_definitions(lua PRIVATE LUA_32BITS)
endif()

if(3DS)
    set(SDL2_INCLUDE_DIRS "$ENV{DEVKITPRO}/portlibs/3ds/include")
    set(SDL2_IMAGE_INCLUDE_DIRS "$ENV{DEVKITPRO}/portlibs/3ds/include")
    set(SDL2_MIXER_INCLUDE_DIRS "$ENV{DEVKITPRO}/portlibs/3ds/include")

    set(PORT_LIBRARIES jpeg png z mad mikmod vorbisidec ogg)
    set(SDL2_LIBRARIES SDL)
    set(SDL2_IMAGE_LIBRARIES SDL_image)
    set(SDL2_MIXER_LIBRARIES SDL_mixer)

    set(CTRU_LIBRARIES citro3d citro2d ctru m)
    #set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".3dsx")
    target_compile_options(${PROJECT_NAME} PRIVATE -g -Wall -Wextra -Wreturn-type -Werror=return-type)
elseif (PSP)
    find_package(PkgConfig REQUIRED)
        pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
        pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)
        pkg_check_modules(SDL2_MIXER REQUIRED IMPORTED_TARGET SDL2_mixer)
elseif(GAMECUBE)
    set(SDL2_INCLUDE_DIRS "$ENV{DEVKITPRO}/portlibs/gamecube/include")
    set(SDL2_IMAGE_INCLUDE_DIRS "$ENV{DEVKITPRO}/portlibs/gamecube/include")
    set(SDL2_MIXER_INCLUDE_DIRS "$ENV{DEVKITPRO}/portlibs/gamecube/include")

    target_compile_options(${PROJECT_NAME} PRIVATE -g -Wall -Wextra -Wreturn-type -Werror=return-type)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Haiku")
    #find_package(PkgConfig REQUIRED)

    #pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)

    set(SDL2_INCLUDE_DIRS "/boot/system/develop/headers/SDL2")
elseif((NOT BSD STREQUAL "") AND NOT APPLE)
    set(SDL2_INCLUDE_DIRS "/usr/local/include")
elseif (NOT (APPLE OR WIN32 OR DREAMCAST))
    find_package(PkgConfig REQUIRED)
    if (LIB_SDL1)
        pkg_check_modules(SDL REQUIRED IMPORTED_TARGET sdl)
        pkg_check_modules(SDL_IMAGE REQUIRED IMPORTED_TARGET SDL_image)
        pkg_check_modules(SDL_MIXER REQUIRED IMPORTED_TARGET SDL_mixer)
    else()
        pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
        pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)
        pkg_check_modules(SDL2_MIXER REQUIRED IMPORTED_TARGET SDL2_mixer)
    endif()
endif()

if (PSP)
    # Still making dumb mistakes in my C++ code :(
    # Force myself to fix these before I ask an AI chatbot, saves valuable water :)
    #target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wreturn-type -Werror=return-type)
    target_compile_options(${PROJECT_NAME} PRIVATE -Wreturn-type -Werror=return-type)

endif()

if (APPLE)
    target_sources(${PROJECT_NAME} PRIVATE
        ${PNG_ASSETS}
        ${OGG_ASSETS}
        ${WAV_ASSETS}
        ${LMAP_ASSETS}
        ${LUA_ASSETS}
        ${APP_ICON}
    )
    set_source_files_properties(
            ${PNG_ASSETS} ${OGG_ASSETS} ${WAV_ASSETS} ${LMAP_ASSETS} ${LUA_ASSETS} ${APP_ICON}
            PROPERTIES MACOSX_PACKAGE_LOCATION "Resources"
    )
    target_compile_options(${PROJECT_NAME} PRIVATE "-F${CMAKE_SOURCE_DIR}/libs/macos")
    target_link_options(${PROJECT_NAME} PRIVATE "-F${CMAKE_SOURCE_DIR}/libs/macos")
endif()

if (PSP)
    target_include_directories(${PROJECT_NAME} PRIVATE
	$ENV{PSPDEV}/psp/include/
        libs/lua-5.5.0/src/
        src/
    )

elseif(DREAMCAST)
    target_include_directories(${PROJECT_NAME} PRIVATE
            ${SDL2_INCLUDE_DIRS}
            ${SDL2_IMAGE_INCLUDE_DIRS}
            ${SDL2_MIXER_INCLUDE_DIRS}
            libs/lua-5.5.0/src/
            /opt/toolchains/dc/kos-ports/include/
            /opt/toolchains/dc/kos/include/
            src/
    )
elseif(3DS)
    target_include_directories(${PROJECT_NAME} PRIVATE
            ${SDL2_INCLUDE_DIRS}
            ${SDL2_IMAGE_INCLUDE_DIRS}
            ${SDL2_MIXER_INCLUDE_DIRS}
            libs/lua-5.5.0/src/
            src/
            "$ENV{DEVKITPRO}/libctru/include"
    )
elseif(GAMECUBE)
    target_include_directories(${PROJECT_NAME} PRIVATE
            ${SDL2_INCLUDE_DIRS}
            libs/lua-5.5.0/src/
            src/
            "$ENV{DEVKITPRO}/libogc/include"
    )
elseif(SDL1_OVERRIDE)
    target_include_directories(${PROJECT_NAME} PRIVATE
            ${SDL_INCLUDE_DIRS}
            libs/lua-5.5.0/src/
            src/
    )
elseif(WIN32 OR LE_PPC_OSX OR LE_OLD_OSX)
    target_include_directories(${PROJECT_NAME} PRIVATE
            ${SDL2_INCLUDE_DIRS}
            ${SDL2_IMAGE_INCLUDE_DIRS}
            ${SDL2_MIXER_INCLUDE_DIRS}
            libs/lua-5.5.0/src/
            src/
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Haiku")
    target_include_directories(${PROJECT_NAME} PRIVATE
            ${SDL2_INCLUDE_DIRS}
            libs/lua-5.5.0/src/
            src/
    )
elseif(APPLE)
    target_include_directories(${PROJECT_NAME} PRIVATE
            ${SDL2_INCLUDE_DIRS}
            ${SDL2_IMAGE_INCLUDE_DIRS}
            ${SDL2_MIXER_INCLUDE_DIRS}
            libs/lua-5.5.0/src/
            src/
    )
elseif((NOT BSD STREQUAL "") AND NOT APPLE)
    target_include_directories(${PROJECT_NAME} PRIVATE
            ${SDL2_INCLUDE_DIRS}
            libs/lua-5.5.0/src/
            src/
    )
else()
    target_include_directories(${PROJECT_NAME} PRIVATE
            PkgConfig::SDL2
            PkgConfig::SDL2_IMAGE
            PkgConfig::SDL2_MIXER
            libs/lua-5.5.0/src/
            src/
    )
endif ()

if (WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE
	    mingw32
        ${SDL2_LIBRARIES}
        ${SDL2_IMAGE_LIBRARIES}
        ${SDL2_MIXER_LIBRARIES}
        lua
    )

    target_link_options(${PROJECT_NAME} PRIVATE
            -static-libgcc
            -static-libstdc++
            -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic
    )

    target_sources(${PROJECT_NAME} PRIVATE ${APP_ICON_RC})

    set_target_properties(${PROJECT_NAME} PROPERTIES
            WIN32_EXECUTABLE TRUE  # Prevents console window
    )
elseif(3DS)
    target_link_directories(${PROJECT_NAME} PRIVATE
            "$ENV{DEVKITPRO}/libctru/lib"
            "$ENV{DEVKITPRO}/portlibs/3ds/lib"
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE
            SDL SDL_image SDL_mixer
            lua
            jpeg png z mad mikmod ogg vorbisidec
            SDL
            citro3d citro2d ctru m
    )

    #dkp_add_asset_target(${PROJECT_NAME}_romfs "${CMAKE_SOURCE_DIR}/assets")

    #dkp_install_assets (${PROJECT_NAME}_romfs TARGETS
    #        "${CMAKE_SOURCE_DIR}/assets"
    #)

    ctr_generate_smdh(${PROJECT_NAME}.smdh
            NAME "${PROJECT_NAME}"
            DESCRIPTION "v${PROJECT_VERSION}"
            AUTHOR "Me!"
    )

    ctr_create_3dsx(${PROJECT_NAME}
            SMDH ${PROJECT_NAME}.smdh
            ROMFS "${CMAKE_SOURCE_DIR}/assets"
    )
elseif(GAMECUBE)
    target_link_directories(${PROJECT_NAME} PRIVATE
            "$ENV{DEVKITPRO}/libogc/lib"
            "$ENV{DEVKITPRO}/portlibs/gamecube/lib"
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE
            SDL2 SDL2_image SDL2_mixer
            lua
            SDL2
    )

    ogc_create_dol(
            ${PROJECT_NAME}
    )
elseif(LIB_SDL1)
    target_link_libraries(${PROJECT_NAME} PRIVATE
            SDL SDL_image SDL_mixer
            lua
            #jpeg png z mad mikmod ogg vorbisidec
            SDL
            lua
    )
elseif(DREAMCAST)
    message(STATUS "SDL Include Dirs: ${SDL_INCLUDE_DIRS}")
    target_link_directories(${PROJECT_NAME} PRIVATE
            /opt/toolchains/dc/kos/addons/lib/dreamcast/
            /opt/toolchains/dc/kos-ports/lib/
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE
            SDL2 SDL2_image SDL2_mixer
            lua
            GL pthread
    )

    kos_add_romdisk(${PROJECT_NAME}
            "${CMAKE_SOURCE_DIR}/assets"
    )
elseif(PS2)
    message(STATUS "PS2SDK: $ENV{PS2SDK}")
    target_link_directories(${PROJECT_NAME} PRIVATE
            $ENV{PS2SDK}/ports/lib/
            $ENV{PS2SDK}/ports_iop/lib/
            $ENV{PS2SDK}/ee/lib/
            $ENV{PS2SDK}/common/lib/
            $ENV{PS2SDK}/iop/lib/
	    $ENV{PS2SDK}/../gsKit/lib/
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE
            SDL2 SDL2_image SDL2_mixer
            lua
	        ps2_drivers xmp modplug gs gskit dmakit patches
            kernel
    )
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND cp ${PROJECT_NAME} ${PROJECT_NAME}.elf
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Haiku")
    target_link_directories(${PROJECT_NAME} PRIVATE
            "/boot/system/develop/lib"
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE
            SDL2 SDL2_image SDL2_mixer
            lua
    )
elseif(UNIX AND (NOT APPLE OR LINUX OR CYGWIN OR PSP))
    message(BSD)
    target_link_directories(${PROJECT_NAME} PRIVATE
            "/usr/local/lib"
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE
            SDL2 SDL2_image SDL2_mixer
            lua
    )
elseif(PSP)
    message(STATUS "PlayStation Portable")

    target_link_directories(${PROJECT_NAME} PRIVATE
	    "$ENV{PSPDEV}/psp/lib"	
    )

    target_link_libraries(${PROJECT_NAME} PRIVATE
            ${SDL2_LIBRARIES}
            ${SDL2_IMAGE_LIBRARIES}
            ${SDL2_MIXER_LIBRARIES}
            lua
    )
else()
    message(STATUS "SDL Include Dirs: ${SDL2_INCLUDE_DIRS}")
    message(STATUS "SDL Link Dirs: ${SDL2_LIBRARIES}")
    target_link_libraries(${PROJECT_NAME} PRIVATE
            ${SDL2_LIBRARIES}
            ${SDL2_IMAGE_LIBRARIES}
            ${SDL2_MIXER_LIBRARIES}
            lua
    )
endif()

if (PSP)
    # Create an EBOOT.PBP file
    create_pbp_file(
        TARGET ${PROJECT_NAME}
        ICON_PATH        ${CMAKE_SOURCE_DIR}/pbp_assets/ICON0.png
        BACKGROUND_PATH  ${CMAKE_SOURCE_DIR}/pbp_assets/PIC1.png
        PREVIEW_PATH     ${CMAKE_SOURCE_DIR}/pbp_assets/PIC0.png
        TITLE ${PROJECT_NAME}
        VERSION 01.00
    )

endif()

if(APPLE)
	if (LE_PPC_OSX)
		set_target_properties(${PROJECT_NAME} PROPERTIES
                # Bundle identity (your existing ones)
                MACOSX_BUNDLE TRUE
                MACOSX_BUNDLE_BUNDLE_NAME ${PROJECT_NAME}
                MACOSX_BUNDLE_BUNDLE_VERSION "1.0"
                MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
                MACOSX_BUNDLE_GUI_IDENTIFIER "org.infitechppc.${PROJECT_NAME}"

                # Icons
                MACOSX_BUNDLE_ICON_FILE "AppIcon.icns"

                # ADD: Xcode universal binary settings
                XCODE_ATTRIBUTE_ARCHS "ppc"
                XCODE_ATTRIBUTE_ONLY_ACTIVE_ARCH "NO"
                XCODE_ATTRIBUTE_VALID_ARCHS "ppc"
                XCODE_ATTRIBUTE_MACOSX_DEPLOYMENT_TARGET "10.4"
                XCODE_ATTRIBUTE_CLANG_CXX_LANGUAGE_STANDARD "c++11"
                XCODE_ATTRIBUTE_CLANG_CXX_LIBRARY "libstdc++"

                # ADD: Code signing ("-" = ad-hoc for local dev)
                XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "-"
                XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic"

                # ADD: rpath so the binary finds embedded frameworks
                INSTALL_RPATH "@executable_path/../Frameworks"
                BUILD_WITH_INSTALL_RPATH TRUE

                # ADD: Xcode scheme working directory (so assets resolve at runtime)
                XCODE_GENERATE_SCHEME TRUE
                XCODE_SCHEME_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        )

        set(SDL2_DYLIB /opt/local/lib/libSDL2.dylib)
        set(SDL2_IMAGE_DYLIB /opt/local/lib/libSDL2_image.dylib)
        set(SDL2_MIXER_DYLIB /opt/local/lib/libSDL2_mixer.dylib)

        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND mkdir -p $<TARGET_FILE_DIR:${PROJECT_NAME}>/../Frameworks

                COMMAND cp ${SDL2_DYLIB} $<TARGET_FILE_DIR:${PROJECT_NAME}>/../Frameworks/
                COMMAND cp ${SDL2_IMAGE_DYLIB} $<TARGET_FILE_DIR:${PROJECT_NAME}>/../Frameworks/
                COMMAND cp ${SDL2_MIXER_DYLIB} $<TARGET_FILE_DIR:${PROJECT_NAME}>/../Frameworks/
        )

        # KEEP: your existing asset bundling
        set_source_files_properties(${PNG_ASSETS} ${OGG_ASSETS} ${WAV_ASSETS} ${LMAP_ASSETS} ${LUA_ASSETS}
                PROPERTIES MACOSX_PACKAGE_LOCATION Resources
        )
    elseif (LE_OLD_OSX)
        set_target_properties(${PROJECT_NAME} PROPERTIES
                # Bundle identity (your existing ones)
                MACOSX_BUNDLE TRUE
                MACOSX_BUNDLE_BUNDLE_NAME ${PROJECT_NAME}
                MACOSX_BUNDLE_BUNDLE_VERSION "1.0"
                MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
                MACOSX_BUNDLE_GUI_IDENTIFIER "org.infitechppc.${PROJECT_NAME}"

                # Icons
                MACOSX_BUNDLE_ICON_FILE "AppIcon.icns"

                # ADD: Xcode universal binary settings
                XCODE_ATTRIBUTE_ARCHS "x86_64"
                XCODE_ATTRIBUTE_ONLY_ACTIVE_ARCH "NO"
                XCODE_ATTRIBUTE_VALID_ARCHS "x86_64"
                XCODE_ATTRIBUTE_MACOSX_DEPLOYMENT_TARGET "10.6"
                XCODE_ATTRIBUTE_CLANG_CXX_LANGUAGE_STANDARD "c++11"
                XCODE_ATTRIBUTE_CLANG_CXX_LIBRARY "libstdc++"

                # ADD: Code signing ("-" = ad-hoc for local dev)
                XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "-"
                XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic"

                # ADD: rpath so the binary finds embedded frameworks
                INSTALL_RPATH "@executable_path/../Frameworks"
                BUILD_WITH_INSTALL_RPATH TRUE

                # ADD: Xcode scheme working directory (so assets resolve at runtime)
                XCODE_GENERATE_SCHEME TRUE
                XCODE_SCHEME_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        )

        set(SDL2_DYLIB /opt/local/lib/libSDL2.dylib)
        set(SDL2_IMAGE_DYLIB /opt/local/lib/libSDL2_image.dylib)
        set(SDL2_MIXER_DYLIB /opt/local/lib/libSDL2_mixer.dylib)

        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND mkdir -p $<TARGET_FILE_DIR:${PROJECT_NAME}>/../Frameworks

                COMMAND cp ${SDL2_DYLIB} $<TARGET_FILE_DIR:${PROJECT_NAME}>/../Frameworks/
                COMMAND cp ${SDL2_IMAGE_DYLIB} $<TARGET_FILE_DIR:${PROJECT_NAME}>/../Frameworks/
                COMMAND cp ${SDL2_MIXER_DYLIB} $<TARGET_FILE_DIR:${PROJECT_NAME}>/../Frameworks/
        )

        # KEEP: your existing asset bundling
        set_source_files_properties(${PNG_ASSETS} ${OGG_ASSETS} ${WAV_ASSETS} ${LMAP_ASSETS} ${LUA_ASSETS}
                PROPERTIES MACOSX_PACKAGE_LOCATION Resources
        )
    else()
        set_target_properties(${PROJECT_NAME} PROPERTIES
                # Bundle identity (your existing ones)
                MACOSX_BUNDLE TRUE
                MACOSX_BUNDLE_BUNDLE_NAME ${PROJECT_NAME}
                MACOSX_BUNDLE_BUNDLE_VERSION "1.0"
                MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
                MACOSX_BUNDLE_GUI_IDENTIFIER "com.materiaresearch.${PROJECT_NAME}"

                # Icons
                MACOSX_BUNDLE_ICON_FILE "AppIcon.icns"

                # ADD: Xcode universal binary settings
                XCODE_ATTRIBUTE_ARCHS "arm64 x86_64"
                XCODE_ATTRIBUTE_ONLY_ACTIVE_ARCH "NO"
                XCODE_ATTRIBUTE_VALID_ARCHS "arm64 x86_64"
                XCODE_ATTRIBUTE_MACOSX_DEPLOYMENT_TARGET "11.0"
                XCODE_ATTRIBUTE_CLANG_CXX_LANGUAGE_STANDARD "c++17"
                XCODE_ATTRIBUTE_CLANG_CXX_LIBRARY "libc++"

                # ADD: Code signing ("-" = ad-hoc for local dev)
                XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "-"
                XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic"

                # ADD: rpath so the binary finds embedded frameworks
                INSTALL_RPATH "@executable_path/../Frameworks"
                BUILD_WITH_INSTALL_RPATH TRUE

                # ADD: Xcode scheme working directory (so assets resolve at runtime)
                XCODE_GENERATE_SCHEME TRUE
                XCODE_SCHEME_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        )

        # ADD: SDL2 frameworks embedded + signed in the bundle
        set_source_files_properties(
                "libs/macos/SDL2.framework"
                "libs/macos/SDL2_image.framework"
                "libs/macos/SDL2_mixer.framework"
                PROPERTIES
                MACOSX_PACKAGE_LOCATION "Frameworks"
                XCODE_FILE_ATTRIBUTES "CodeSignOnCopy"
        )
        target_sources(${PROJECT_NAME} PRIVATE
                "libs/macos/SDL2.framework"
                "libs/macos/SDL2_image.framework"
                "libs/macos/SDL2_mixer.framework"
        )

        # KEEP: your existing dylibbundler install step
        execute_process(COMMAND ditto
                ${CMAKE_SOURCE_DIR}/libs/macos/SDL2.framework
                ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.app/Contents/Frameworks/SDL2.framework
        )
        execute_process(COMMAND ditto
                ${CMAKE_SOURCE_DIR}/libs/macos/SDL2_image.framework
                ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.app/Contents/Frameworks/SDL2_image.framework
        )
        execute_process(COMMAND ditto
                ${CMAKE_SOURCE_DIR}/libs/macos/SDL2_mixer.framework
                ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.app/Contents/Frameworks/SDL2_mixer.framework
        )

        # KEEP: your existing asset bundling
        set_source_files_properties(${PNG_ASSETS} ${OGG_ASSETS} ${WAV_ASSETS} ${LMAP_ASSETS} ${LUA_ASSETS}
                PROPERTIES MACOSX_PACKAGE_LOCATION Resources
        )
    endif()
endif()



if (NOT (APPLE OR 3DS OR DREAMCAST))
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        ${PNG_ASSETS}
        ${CMAKE_BINARY_DIR}
    )

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        ${OGG_ASSETS}
        ${CMAKE_BINARY_DIR}
    )

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        ${WAV_ASSETS}
        ${CMAKE_BINARY_DIR}
    )

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        ${LMAP_ASSETS}
        ${CMAKE_BINARY_DIR}
    )

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
            ${LUA_ASSETS}
            ${CMAKE_BINARY_DIR}
    )
endif()

if(APPLE)
	if (LE_PPC_OSX)
		# Versioned dylibs
        set(SDL2_DYLIB /opt/local/lib/libSDL2-2.0.0.dylib)
        set(SDL2_IMAGE_DYLIB /opt/local/lib/libSDL2_image-2.0.0.dylib)
        set(SDL2_MIXER_DYLIB /opt/local/lib/libSDL2_mixer-2.0.0.dylib)

        # Post-build: copy dylibs into the app bundle's Frameworks folder
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                # Create Frameworks directory inside bundle
                COMMAND mkdir -p "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>/Contents/Frameworks"

                # Copy SDL2 dylibs
                COMMAND cp ${SDL2_DYLIB} "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>/Contents/Frameworks/"
                COMMAND cp ${SDL2_IMAGE_DYLIB} "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>/Contents/Frameworks/"
                COMMAND cp ${SDL2_MIXER_DYLIB} "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>/Contents/Frameworks/"

                # Fix install_name to @rpath inside the bundle
                COMMAND install_name_tool -change ${SDL2_DYLIB} @executable_path/../Frameworks/libSDL2-2.0.0.dylib "$<TARGET_FILE:${PROJECT_NAME}>"
                COMMAND install_name_tool -change ${SDL2_IMAGE_DYLIB} @executable_path/../Frameworks/libSDL2_image-2.0.0.dylib "$<TARGET_FILE:${PROJECT_NAME}>"
                COMMAND install_name_tool -change ${SDL2_MIXER_DYLIB} @executable_path/../Frameworks/libSDL2_mixer-2.0.0.dylib "$<TARGET_FILE:${PROJECT_NAME}>"

                # Optional: remove quarantine attributes (for local dev)
                COMMAND xattr -cr "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>"

                # Optional: ad-hoc code sign the bundle
                #        COMMAND codesign --force --sign - "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>"

                COMMENT "Embedding SDL2 dylibs and signing app bundle"
        )
    elseif (LE_OLD_OSX)
        # Versioned dylibs
        set(SDL2_DYLIB /opt/local/lib/libSDL2-2.0.0.dylib)
        set(SDL2_IMAGE_DYLIB /opt/local/lib/libSDL2_image-2.0.0.dylib)
        set(SDL2_MIXER_DYLIB /opt/local/lib/libSDL2_mixer-2.0.0.dylib)

        # Post-build: copy dylibs into the app bundle's Frameworks folder
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                # Create Frameworks directory inside bundle
                COMMAND mkdir -p "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>/Contents/Frameworks"

                # Copy SDL2 dylibs
                COMMAND cp ${SDL2_DYLIB} "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>/Contents/Frameworks/"
                COMMAND cp ${SDL2_IMAGE_DYLIB} "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>/Contents/Frameworks/"
                COMMAND cp ${SDL2_MIXER_DYLIB} "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>/Contents/Frameworks/"

                # Fix install_name to @rpath inside the bundle
                COMMAND install_name_tool -change ${SDL2_DYLIB} @rpath/libSDL2-2.0.0.dylib "$<TARGET_FILE:${PROJECT_NAME}>"
                COMMAND install_name_tool -change ${SDL2_IMAGE_DYLIB} @rpath/libSDL2_image-2.0.0.dylib "$<TARGET_FILE:${PROJECT_NAME}>"
                COMMAND install_name_tool -change ${SDL2_MIXER_DYLIB} @rpath/libSDL2_mixer-2.0.0.dylib "$<TARGET_FILE:${PROJECT_NAME}>"

                # Optional: remove quarantine attributes (for local dev)
                COMMAND xattr -cr "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>"

                # Optional: ad-hoc code sign the bundle
                #        COMMAND codesign --force --sign - "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>"

                COMMENT "Embedding SDL2 dylibs and signing app bundle"
        )
    else()
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND xattr -cr "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>"
                COMMAND codesign --force --sign -
                "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>/Contents/Frameworks/SDL2.framework"
                COMMAND codesign --force --sign -
                "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>/Contents/Frameworks/SDL2_image.framework"
                COMMAND codesign --force --sign -
                "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>/Contents/Frameworks/SDL2_mixer.framework"
                COMMAND codesign --force --sign -
                "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>"
                COMMENT "Signing frameworks and bundle..."
        )
    endif()
endif()

if (WIN32)
    set(SDL2_DLL_DIR "${SDL2_DIR}/bin")

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        # SDL2 DLLs
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${SDL2_DLL_DIR}/SDL2.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${SDL2_DLL_DIR}/SDL2_image.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${SDL2_DLL_DIR}/SDL2_mixer.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    )

    get_filename_component(MINGW_COMPILER_REAL ${CMAKE_C_COMPILER} REALPATH)
    get_filename_component(MINGW_TOOLCHAIN_DIR ${MINGW_COMPILER_REAL} DIRECTORY)
    if (LE32BIT)
        if (CMAKE_HOST_APPLE OR LE_WINXP)
            set(MINGW_DLL_DIR "${MINGW_TOOLCHAIN_DIR}/../i686-w64-mingw32/bin")
        else()
            set(MINGW_DLL_DIR "${MINGW_TOOLCHAIN_DIR}/../i686-w64-mingw32/lib")
        endif()
    else()
        if (CMAKE_HOST_APPLE OR LE_WINXP)
            set(MINGW_DLL_DIR "${MINGW_TOOLCHAIN_DIR}/../x86_64-w64-mingw32/bin")
        else()
            set(MINGW_DLL_DIR "${MINGW_TOOLCHAIN_DIR}/../x86_64-w64-mingw32/lib")
        endif()
    endif()

    if (LE_WINXP)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${MINGW_DLL_DIR}/libwinpthread-1.dll"
                $<TARGET_FILE_DIR:${PROJECT_NAME}>
        )
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${MINGW_DLL_DIR}/libc++.dll"
                $<TARGET_FILE_DIR:${PROJECT_NAME}>
        )
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${MINGW_DLL_DIR}/libunwind.dll"
                $<TARGET_FILE_DIR:${PROJECT_NAME}>
        )
    else()
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${MINGW_DLL_DIR}/libwinpthread-1.dll"
                $<TARGET_FILE_DIR:${PROJECT_NAME}>
        )
    endif ()
endif()
