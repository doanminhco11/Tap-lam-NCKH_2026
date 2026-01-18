cmake_minimum_required(VERSION 3.10)
project(DigitalTwin_ECG)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Khai báo đường dẫn header
include_directories(${CMAKE_SOURCE_DIR}/models)
include_directories(${CMAKE_SOURCE_DIR}/viewmodels)
include_directories(${CMAKE_SOURCE_DIR})

find_package(Threads REQUIRED)
add_executable(DigitalTwinApp main.cpp)

if(WIN32)
    target_link_libraries(DigitalTwinApp Threads::Threads ws2_32 crypt32)
else()
    target_link_libraries(DigitalTwinApp Threads::Threads)
endif()

# =========================================================
# 🛠️ KHU VỰC TỰ ĐỘNG SAO CHÉP (AUTO-COPY ZONES)
# =========================================================
# Tại đây, bạn liệt kê tất cả những thư mục/file muốn mang theo khi Build
# Cú pháp: file(COPY ${CMAKE_SOURCE_DIR}/<Tên_Thư_Mục> DESTINATION ${CMAKE_BINARY_DIR})
# ---------------------------------------------------------

# 1. Copy thư mục Giao diện & Dữ liệu
file(COPY ${CMAKE_SOURCE_DIR}/www 
     DESTINATION ${CMAKE_BINARY_DIR})

# 2. Copy thư mục Models (Nếu bạn muốn file exe đọc trực tiếp cấu trúc model)
file(COPY ${CMAKE_SOURCE_DIR}/models 
     DESTINATION ${CMAKE_BINARY_DIR})

# 3. Copy thư mục ViewModels
file(COPY ${CMAKE_SOURCE_DIR}/viewmodels 
     DESTINATION ${CMAKE_BINARY_DIR})

# 4. (Ví dụ) Copy các file lẻ khác nếu có (như config, license...)
# file(COPY ${CMAKE_SOURCE_DIR}/config.ini DESTINATION ${CMAKE_BINARY_DIR})

message(STATUS "--> [DONE] Da dong bo toan bo cau truc thu muc vao Build.")