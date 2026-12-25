cmake_minimum_required(VERSION 3.16)
project(mh3u_se_zh VERSION 1.5.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Core Gui Widgets REQUIRED)

set(CORE_DIR "app/MH3U Save Editor/MH3U Save Editor")
set(GUI_DIR "app/MH3U Save Editor GUI/MH3U Save Editor GUI")

add_library(mh3u_core STATIC
    "${CORE_DIR}/mh3u_ds.cpp"
    "${CORE_DIR}/mh3u_ds.hpp"
    "${CORE_DIR}/mh3u_se.cpp"
    "${CORE_DIR}/mh3u_se.hpp"
    "${CORE_DIR}/main.hpp"
)
target_include_directories(mh3u_core PUBLIC "${CORE_DIR}")

set(GUI_SOURCES
    "${GUI_DIR}/main.cpp"
    "${GUI_DIR}/main.hpp"
    "${GUI_DIR}/applog.cpp"
    "${GUI_DIR}/applog.hpp"
    "${GUI_DIR}/version.hpp"
    "${GUI_DIR}/win11theme.cpp"
    "${GUI_DIR}/win11theme.hpp"
    "${GUI_DIR}/aboutdialog.cpp"
    "${GUI_DIR}/aboutdialog.hpp"
    "${GUI_DIR}/mh3u_sv.cpp"
    "${GUI_DIR}/mh3u_sv.hpp"
    "${GUI_DIR}/widget/lookup.hpp"
    "${GUI_DIR}/widget/qarmor.cpp"
    "${GUI_DIR}/widget/qarmor.hpp"
    "${GUI_DIR}/widget/qbox.cpp"
    "${GUI_DIR}/widget/qbox.hpp"
    "${GUI_DIR}/widget/qcharacter.cpp"
    "${GUI_DIR}/widget/qcharacter.hpp"
    "${GUI_DIR}/widget/qcharm.cpp"
    "${GUI_DIR}/widget/qcharm.hpp"
    "${GUI_DIR}/widget/qchest.cpp"
    "${GUI_DIR}/widget/qchest.hpp"
    "${GUI_DIR}/widget/qequipment.cpp"
    "${GUI_DIR}/widget/qequipment.hpp"
    "${GUI_DIR}/widget/qinventory.cpp"
    "${GUI_DIR}/widget/qinventory.hpp"
    "${GUI_DIR}/widget/qitem.cpp"
    "${GUI_DIR}/widget/qitem.hpp"
    "${GUI_DIR}/widget/qoption.cpp"
    "${GUI_DIR}/widget/qoption.hpp"
    "${GUI_DIR}/widget/qpouch.cpp"
    "${GUI_DIR}/widget/qpouch.hpp"
    "${GUI_DIR}/widget/qweapon.cpp"
    "${GUI_DIR}/widget/qweapon.hpp"
    "packaging/app.qrc"
)

add_executable(mh3u_se_gui WIN32 ${GUI_SOURCES})
target_include_directories(mh3u_se_gui PRIVATE "${GUI_DIR}" "${GUI_DIR}/widget")
target_link_libraries(mh3u_se_gui PRIVATE mh3u_core Qt6::Widgets Qt6::Gui Qt6::Core)
target_compile_definitions(mh3u_se_gui PRIVATE MH3U_VERSION_STR="${PROJECT_VERSION}")

if(WIN32)
    enable_language(RC)
    target_sources(mh3u_se_gui PRIVATE "packaging/windows.rc")
    target_link_libraries(mh3u_se_gui PRIVATE dwmapi shell32)
endif()

set_target_properties(mh3u_se_gui PROPERTIES OUTPUT_NAME "MH3U Save Editor GUI")
