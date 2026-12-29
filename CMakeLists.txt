cmake_minimum_required(VERSION 3.16)

project(FlatExtract VERSION 1.6.0 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets LinguistTools)
find_package(ZLIB REQUIRED)
find_package(PkgConfig REQUIRED)

# QuaZip 1.x (Arch and newer distributions) provides a CMake package.
# Debian/Ubuntu/Mint still ship QuaZip 0.9.x, which only provides
# quazip.pc, so fall back to pkg-config there.
find_package(QuaZip-Qt5 QUIET)
set(FLATEXTRACT_QUAZIP_INCLUDE_DIRS "")
if(QuaZip-Qt5_FOUND)
    set(FLATEXTRACT_QUAZIP_TARGET QuaZip::QuaZip)
    message(STATUS "Using QuaZip 1.x via find_package(QuaZip-Qt5)")
else()
    pkg_check_modules(QUAZIP_LEGACY REQUIRED IMPORTED_TARGET quazip)
    find_path(FLATEXTRACT_QUAZIP_LEGACY_INCLUDE_DIR
        NAMES quazip.h
        PATH_SUFFIXES quazip5
        DOC "QuaZip 0.9.x include directory")
    if(NOT FLATEXTRACT_QUAZIP_LEGACY_INCLUDE_DIR)
        message(FATAL_ERROR "QuaZip headers were not found (expected quazip5/quazip.h)")
    endif()
    set(FLATEXTRACT_QUAZIP_TARGET PkgConfig::QUAZIP_LEGACY)
    set(FLATEXTRACT_QUAZIP_INCLUDE_DIRS "${FLATEXTRACT_QUAZIP_LEGACY_INCLUDE_DIR}")
    message(STATUS "Using legacy QuaZip 0.9.x via pkg-config")
endif()

# These libraries are not currently referenced by the source. Keep them
# optional so the project also builds where their -dev packages are absent.
pkg_check_modules(CDIO QUIET IMPORTED_TARGET libcdio)
pkg_check_modules(CDIOPP QUIET IMPORTED_TARGET libcdio++)
pkg_check_modules(ISO9660 QUIET IMPORTED_TARGET libiso9660)
pkg_check_modules(R2 QUIET IMPORTED_TARGET r_core)

# libudfread is loaded at runtime (see src/gameiso.cpp) so PlayStation 3
# UDF images work whenever the library is installed, without making it a hard
# build requirement. Detect it here so configure output reflects whether
# the build environment can exercise UDF extraction.
pkg_check_modules(LIBUDFREAD QUIET libudfread)

set(PROJECT_SOURCES
    src/main.cpp
    src/languagemanager.cpp
    src/languagemanager.h
    src/mainwindow.cpp
    src/mainwindow.h
    src/mainwindow.ui
    src/externalstorage.cpp
    src/externalstorage.h
    src/tool.h
    src/tool.cpp
    src/multiarchive.h
    src/multiarchive.cpp
    src/debughelper.h
    src/debughelper.cpp
    src/progresshelper.h
    src/progresshelper.cpp
    src/extractprogress.h
    src/isotool.h
    src/isotool.cpp
    src/gameiso.h
    src/gameiso.cpp
    src/xboxog_iso.h
    src/xboxog_iso.cpp
    src/Xtool.h
    src/Xtool.cpp
    src/iso_reader.h
    src/xex_parser.h
    src/stfs_reader.h
    src/tarextract.cpp
    src/tarextract.h
    src/genrate.cpp
    src/UtilityXex/genrated.h
    src/settingsdialog.h
    src/settingsdialog.cpp
    src/settingsdialog.ui
    src/extractthread.h
    src/extractthread.cpp
    src/threadhub.cpp
    src/threadhub.h
    assets/resources.qrc
    assets/resource.qrc
    assets/styles/style.qss
    assets/styles/light.qss
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(FlatExtract
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET FlatExtract APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(FlatExtract SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(FlatExtract
            ${PROJECT_SOURCES}
        )
    endif()
endif()

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.FlatExtract)
endif()
set_target_properties(FlatExtract PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS FlatExtract
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(FlatExtract)
endif()

set(FLATEXTRACT_OPTIONAL_LIBS "")
foreach(_dep CDIO CDIOPP ISO9660 R2)
    if(${_dep}_FOUND)
        list(APPEND FLATEXTRACT_OPTIONAL_LIBS PkgConfig::${_dep})
    endif()
endforeach()

target_link_libraries(FlatExtract PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    ${FLATEXTRACT_QUAZIP_TARGET}
    ZLIB::ZLIB
    archive
    ${FLATEXTRACT_OPTIONAL_LIBS}
)

target_include_directories(FlatExtract PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/UtilityXex"
    ${FLATEXTRACT_QUAZIP_INCLUDE_DIRS}
)

# ── Translations ────────────────────────────────────────────
set(FLATEXTRACT_TRANSLATIONS
    translations/flatextract_ar.ts
    translations/flatextract_de.ts
    translations/flatextract_es.ts
    translations/flatextract_fr.ts
    translations/flatextract_ru.ts
    translations/flatextract_tr.ts
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_add_translation(FLATEXTRACT_QM_FILES ${FLATEXTRACT_TRANSLATIONS})
else()
    qt5_add_translation(FLATEXTRACT_QM_FILES ${FLATEXTRACT_TRANSLATIONS})
endif()

# qt5_add_translation() only creates custom commands. Attach them to a real
# target so the .qm files exist before linking and before the install step.
add_custom_target(flatextract_translations ALL DEPENDS ${FLATEXTRACT_QM_FILES})
add_dependencies(FlatExtract flatextract_translations)

add_custom_command(TARGET FlatExtract POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:FlatExtract>/translations"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${FLATEXTRACT_QM_FILES} "$<TARGET_FILE_DIR:FlatExtract>/translations"
    COMMENT "Copying translations next to the executable"
)

message(STATUS "QuaZip target: ${FLATEXTRACT_QUAZIP_TARGET}")
message(STATUS "libcdio found: ${CDIO_FOUND}")
message(STATUS "libiso9660 found: ${ISO9660_FOUND}")
message(STATUS "radare2 found: ${R2_FOUND}")
if(LIBUDFREAD_FOUND)
    message(STATUS "libudfread found: ${LIBUDFREAD_VERSION} (PS3 UDF support enabled)")
else()
    message(STATUS "libudfread not found (PS3 UDF support will need it at runtime)")
endif()


# ── Desktop integration and documentation ───────────────────
install(FILES assets/app-icons/FlatExtract-Base.png
        DESTINATION share/icons/hicolor/512x512/apps
        RENAME flat_extract.png)
install(FILES assets/linux/flat_extract.desktop
        DESTINATION share/applications)
install(FILES LICENSE NOTICE
        DESTINATION share/doc/flatextract)
install(FILES ${FLATEXTRACT_QM_FILES}
        DESTINATION ${CMAKE_INSTALL_DATADIR}/flatextract/translations)

# ============================================================
# CPack configuration (Debian / Ubuntu / Linux Mint)
# ============================================================
set(CPACK_PACKAGE_NAME "flatextract")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "A simple tool to extract archives and game disc images.")
set(CPACK_PACKAGE_DESCRIPTION "FlatExtract is a Qt5 desktop application for extracting ZIP, TAR, ISO 9660 and game disc images.")
set(CPACK_PACKAGE_VENDOR "NGF76")
set(CPACK_PACKAGE_CONTACT "NGF76 <bhrby36@gmail.com>")
set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/NGF76/FlatExtract")
set(CPACK_PACKAGE_FILE_NAME "FlatExtract-${PROJECT_VERSION}-Linux-${CMAKE_SYSTEM_PROCESSOR}")

set(CPACK_GENERATOR "DEB")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "NGF76 <bhrby36@gmail.com>")
set(CPACK_DEBIAN_PACKAGE_SECTION "utils")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_PACKAGE_RECOMMENDS "libudfread0 | libudfread0t64, qttranslations5-l10n")
set(CPACK_DEBIAN_PACKAGE_HOMEPAGE "https://github.com/NGF76/FlatExtract")

# CPack falls back to the host architecture when dpkg is unavailable, so map
# the CMake processor name to the Debian architecture explicitly.
if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64)$")
    set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "amd64")
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64)$")
    set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "arm64")
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^arm")
    set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "armhf")
else()
    set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "${CMAKE_SYSTEM_PROCESSOR}")
endif()

include(CPack)




