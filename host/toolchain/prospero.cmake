#   Copyright (C) 2026 John Törnblom
#
# This file is free software; you can redistribute it and/or modify it
# under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program; see the file COPYING. If not see
# <http://www.gnu.org/licenses/>.

set(LIBRE_SCE_SDK "${CMAKE_CURRENT_LIST_DIR}/.." CACHE PATH "")
set(PROSPERO TRUE)

# The PS5 is running a modified FreeBSD kernel on a x86_64 CPU
set(CMAKE_SYSTEM_PROCESSOR x86_64)
set(CMAKE_SYSTEM_NAME FreeBSD)
set(CMAKE_SYSTEM_VERSION 11)
set(CMAKE_CROSSCOMPILING 1)

# Set sysroot and search paths
set(CMAKE_SYSROOT "${LIBRE_SCE_SDK}/prospero")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM BOTH)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

# Set prefix (on the target platform)
set(CMAKE_INSTALL_PREFIX "/user/local" CACHE PATH "")

# Increase default verbosity in makefiles
set(CMAKE_VERBOSE_MAKEFILE ON CACHE BOOL "")

# We only support positional independent executables
set(BUILD_SHARED_LIBS OFF CACHE INTERNAL "Shared libs turned off by default")
set(CMAKE_POSITION_INDEPENDENT_CODE ON CACHE BOOL "")

# Set external tool dependencies
set(CMAKE_ASM_COMPILER ${LIBRE_SCE_SDK}/bin/prospero-as CACHE PATH "")
set(CMAKE_C_COMPILER ${LIBRE_SCE_SDK}/bin/prospero-clang CACHE PATH "")
set(CMAKE_CXX_COMPILER ${LIBRE_SCE_SDK}/bin/prospero-clang++ CACHE PATH "")
set(CMAKE_LINKER ${LIBRE_SCE_SDK}/bin/prospero-lld CACHE PATH "")

set(CMAKE_AR ${LIBRE_SCE_SDK}/bin/prospero-ar CACHE PATH "")
set(CMAKE_C_COMPILER_AR ${LIBRE_SCE_SDK}/bin/prospero-ar CACHE PATH "")
set(CMAKE_CXX_COMPILER_AR ${LIBRE_SCE_SDK}/bin/prospero-ar CACHE PATH "")

set(CMAKE_RANLIB ${LIBRE_SCE_SDK}/bin/prospero-ranlib CACHE PATH "")
set(CMAKE_C_COMPILER_RANLIB ${LIBRE_SCE_SDK}/bin/prospero-ranlib CACHE PATH "")
set(CMAKE_CXX_COMPILER_RANLIB ${LIBRE_SCE_SDK}/bin/prospero-ranlib CACHE PATH "")

set(CMAKE_STRIP ${LIBRE_SCE_SDK}/bin/prospero-strip CACHE PATH "")

set(PKG_CONFIG_EXECUTABLE ${LIBRE_SCE_SDK}/bin/prospero-pkg-config CACHE PATH "")
set(CMAKE_FIND_PACKAGE_PREFER_CONFIG TRUE)

set(DEPLOY ${LIBRE_SCE_SDK}/bin/prospero-deploy CACHE PATH "")
set(ELF2SELF ${LIBRE_SCE_SDK}/bin/prospero-elf2self CACHE PATH "")
set(MKPARAM ${LIBRE_SCE_SDK}/bin/prospero-mkparam CACHE PATH "")
set(MKDDS ${LIBRE_SCE_SDK}/bin/prospero-mkdds CACHE PATH "")
set(MKGP5 ${LIBRE_SCE_SDK}/bin/prospero-mkgp5 CACHE PATH "")
set(MKPKG ${LIBRE_SCE_SDK}/bin/prospero-mkpkg CACHE PATH "")

function(prospero_add_self target)
  if(ARGC GREATER 2)
    message(FATAL_ERROR "prospero_add_self: unknown arguments: ${ARGN}")
  endif()
  set(out "$<TARGET_FILE_NAME:${target}>.self")
  if(ARGC EQUAL 2)
    set(out "${ARGV1}")
  endif()
  if(NOT IS_ABSOLUTE "${out}")
    set(out "$<TARGET_FILE_DIR:${target}>/${out}")
  endif()
  add_custom_command(TARGET ${target} POST_BUILD
    COMMAND ${ELF2SELF} $<TARGET_FILE:${target}> ${out}
    VERBATIM)
  set_property(TARGET ${target} APPEND PROPERTY ADDITIONAL_CLEAN_FILES ${out})
endfunction()

function(prospero_add_pkg target)
  cmake_parse_arguments(PARSE_ARGV 1 ARG ""
    "TITLE;TITLE_ID;CONTENT_ID;VERSION;MASTER_VERSION;CATEGORY;SYSTEM_VER;DOWNLOAD_DATA_SIZE"
    "ASSETS;MODULES")

  if(ARG_UNPARSED_ARGUMENTS)
    message(FATAL_ERROR "prospero_add_pkg: unknown arguments: ${ARG_UNPARSED_ARGUMENTS}")
  endif()
  if(NOT ARG_TITLE OR NOT ARG_TITLE_ID)
    message(FATAL_ERROR "prospero_add_pkg: TITLE and TITLE_ID are required")
  endif()
  foreach(default VERSION=01.000.000 MASTER_VERSION=01.00 CATEGORY=0
                  SYSTEM_VER=0x0100000000000000 DOWNLOAD_DATA_SIZE=0)
    string(REPLACE "=" ";" default ${default})
    list(GET default 0 key)
    if(NOT DEFINED ARG_${key})
      list(GET default 1 ARG_${key})
    endif()
  endforeach()
  if(NOT ARG_CONTENT_ID)
    string(TOUPPER "${ARG_TITLE}0000000000000000" label)
    string(REGEX REPLACE "[^A-Z0-9]" "" label "${label}")
    string(SUBSTRING "${label}" 0 16 label)
    set(ARG_CONTENT_ID "IV0000-${ARG_TITLE_ID}_00-${label}")
  endif()

  set(app0 ${CMAKE_CURRENT_BINARY_DIR}/${target}_app0)
  set(pkg ${CMAKE_CURRENT_BINARY_DIR}/${ARG_CONTENT_ID}.pkg)
  set(files eboot.bin sce_sys/param.json)

  add_custom_command(OUTPUT ${app0}/eboot.bin
    COMMAND ${CMAKE_COMMAND} -E make_directory ${app0}
    COMMAND ${ELF2SELF} $<TARGET_FILE:${target}> ${app0}/eboot.bin
    DEPENDS ${target} VERBATIM)

  add_custom_command(OUTPUT ${app0}/sce_sys/param.json
    COMMAND ${CMAKE_COMMAND} -E make_directory ${app0}/sce_sys
    COMMAND ${MKPARAM} -i applicationCategoryType=${ARG_CATEGORY}
                       -s applicationDrmType=standard
                       -s contentId=${ARG_CONTENT_ID}
                       -s contentVersion=${ARG_VERSION}
                       -i downloadDataSize=${ARG_DOWNLOAD_DATA_SIZE}
                       -s localizedParameters.defaultLanguage=en-US
                       -s "localizedParameters.en-US.titleName=${ARG_TITLE}"
                       -s masterVersion=${ARG_MASTER_VERSION}
                       -s requiredSystemSoftwareVersion=${ARG_SYSTEM_VER}
                       -s titleId=${ARG_TITLE_ID}
                       ${app0}/sce_sys/param.json
    VERBATIM)

  foreach(module ${ARG_MODULES})
    get_filename_component(src ${module} ABSOLUTE
                           BASE_DIR ${CMAKE_SYSROOT}/user/local/lib)
    get_filename_component(name ${src} NAME)
    add_custom_command(OUTPUT ${app0}/sce_module/${name}
      COMMAND ${CMAKE_COMMAND} -E make_directory ${app0}/sce_module
      COMMAND ${ELF2SELF} ${src} ${app0}/sce_module/${name}
      DEPENDS ${src} VERBATIM)
    list(APPEND files sce_module/${name})
  endforeach()

  # Assets are not copied, prospero-mkgp5 reads them where they are (-C)
  set(assets "")
  set(asset_deps "")
  foreach(asset ${ARG_ASSETS})
    get_filename_component(asset ${asset} ABSOLUTE)
    file(RELATIVE_PATH dst ${CMAKE_CURRENT_SOURCE_DIR} ${asset})
    if(dst STREQUAL "" OR dst MATCHES "^\\.\\./")
      message(FATAL_ERROR "prospero_add_pkg: ${asset} is not in ${CMAKE_CURRENT_SOURCE_DIR}")
    endif()
    if(IS_DIRECTORY ${asset})
      # With the directories, since removing a file changes its directory
      file(GLOB_RECURSE srcs CONFIGURE_DEPENDS LIST_DIRECTORIES true ${asset}/*)
      list(APPEND asset_deps ${asset} ${srcs})
    else()
      list(APPEND asset_deps ${asset})
    endif()
    list(APPEND assets ${dst})
  endforeach()

  # The PS5 only shows these pictures as DDS
  foreach(pic pic0 pic1)
    set(src ${CMAKE_CURRENT_SOURCE_DIR}/sce_sys/${pic})
    if(${src}.png IN_LIST asset_deps AND NOT ${src}.dds IN_LIST asset_deps)
      add_custom_command(OUTPUT ${app0}/sce_sys/${pic}.dds
        COMMAND ${CMAKE_COMMAND} -E make_directory ${app0}/sce_sys
        COMMAND ${MKDDS} ${src}.png ${app0}/sce_sys/${pic}.dds
        DEPENDS ${src}.png VERBATIM)
      list(APPEND files sce_sys/${pic}.dds)
    endif()
  endforeach()

  if(assets)
    list(PREPEND assets -C ${CMAKE_CURRENT_SOURCE_DIR})
  endif()

  list(TRANSFORM files PREPEND ${app0}/ OUTPUT_VARIABLE deps)
  add_custom_command(OUTPUT ${pkg}
    COMMAND ${MKGP5} -c ${ARG_CONTENT_ID} -o ${target}.gp5 ${files} ${assets}
    COMMAND ${MKPKG} -o ${pkg} ${target}.gp5
    WORKING_DIRECTORY ${app0}
    DEPENDS ${deps} ${asset_deps} VERBATIM)
  add_custom_target(${target}_pkg ALL DEPENDS ${pkg})
endfunction()
