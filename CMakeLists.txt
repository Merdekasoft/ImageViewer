cmake_minimum_required(VERSION 3.16)
project(photoviewer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets PrintSupport Svg)

# Tombol jendela mengikuti tema dekorasi KWin (BOS/BOSWin) lewat pustaka kecil tanpa titlebar bawaan.
set(BOS_BUILD_EXAMPLE OFF CACHE BOOL "Bangun aplikasi contoh bos-window-controls" FORCE)
add_subdirectory(qt-integration)

add_executable(photoviewer main.cpp Theme.cpp Theme.h)
target_link_libraries(photoviewer PRIVATE Qt6::Widgets Qt6::PrintSupport bos-window-controls)

# Install executable
install(TARGETS photoviewer
    RUNTIME DESTINATION bin
)

# Install desktop file
install(FILES photoviewer.desktop
    DESTINATION share/applications
)

# Install icon
install(FILES photoviewer.svg
    DESTINATION share/icons/hicolor/scalable/apps
    RENAME photoviewer.svg
)

# Install MIME package
install(FILES photoviewer-mime.xml
    DESTINATION share/mime/packages
    RENAME photoviewer.xml
)

# CPack configuration for DEB
set(CPACK_GENERATOR "DEB")
set(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Photo Viewer - Windows 7 style image viewer")
set(CPACK_PACKAGE_DESCRIPTION_FILE "${CMAKE_CURRENT_SOURCE_DIR}/README.md")
set(CPACK_PACKAGE_VENDOR "lia")
set(CPACK_PACKAGE_CONTACT "lia")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "lia")
set(CPACK_DEBIAN_PACKAGE_SECTION "graphics")
set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libqt6widgets6, libqt6printsupport6, libqt6svg6, libc6, libstdc++6, libglib2.0-0")
set(CPACK_DEBIAN_ARCHITECTURE "${CMAKE_SYSTEM_PROCESSOR}")
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
set(CPACK_STRIP_FILES TRUE)
set(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA "${CMAKE_CURRENT_SOURCE_DIR}/debian/postinst")

include(CPack)