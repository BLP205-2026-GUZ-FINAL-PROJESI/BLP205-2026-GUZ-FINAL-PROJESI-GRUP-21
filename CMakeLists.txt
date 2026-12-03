cmake_minimum_required(VERSION 3.15)
project(KampusKutuphane CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Tum .cpp ve .h dosyalarini bulur, build klasorunun icindekileri disarida birakir
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.h")
list(FILTER SOURCES EXCLUDE REGEX "/build/")
list(FILTER HEADERS EXCLUDE REGEX "/build/")

# Ayni isimli dosya birden fazla klasorde varsa uyarir (eski bir kopya kalmis olabilir)
set(SEEN_NAMES "")
foreach(DOSYA ${SOURCES} ${HEADERS})
    get_filename_component(DOSYA_ADI "${DOSYA}" NAME)
    if(DOSYA_ADI IN_LIST SEEN_NAMES)
        message(WARNING "Ayni isimli dosya birden fazla yerde var: ${DOSYA_ADI} -> ${DOSYA}")
    endif()
    list(APPEND SEEN_NAMES "${DOSYA_ADI}")
endforeach()

add_executable(my_app ${SOURCES})

# Basliklarin bulundugu her klasoru include yoluna ekler,
# boylece #include "modul1.h" dosyalar hangi klasorde olursa olsun bulunur
set(INCLUDE_DIRS "")
foreach(BASLIK ${HEADERS})
    get_filename_component(BASLIK_KLASORU "${BASLIK}" DIRECTORY)
    list(APPEND INCLUDE_DIRS "${BASLIK_KLASORU}")
endforeach()
list(REMOVE_DUPLICATES INCLUDE_DIRS)
target_include_directories(my_app PRIVATE ${INCLUDE_DIRS})