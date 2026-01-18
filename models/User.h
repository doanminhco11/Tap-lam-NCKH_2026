#pragma once // Chỉ định file này chỉ được nạp 1 lần
#include <string>

// MODEL: Chỉ chứa dữ liệu, không chứa logic
struct User {
    std::string username;
    std::string password;
    std::string fullName;
    
    // Constructor (Hàm tạo)
    User(std::string u, std::string p, std::string name) 
        : username(u), password(p), fullName(name) {}
};