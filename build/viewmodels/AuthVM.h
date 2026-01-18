#pragma once
#include <string>
#include <iostream>

class AuthViewModel {
public:
    // Hàm xử lý logic đăng nhập
    std::string checkLogin(std::string body) {
        // Logic kiểm tra đơn giản
        if (body.find("admin") != std::string::npos && 
            body.find("123456") != std::string::npos) {
            return "{ \"status\": \"success\" }";
        }
        return "{ \"status\": \"fail\" }";
    }
};