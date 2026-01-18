#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

struct User {
    std::string stt;
    std::string name;
    std::string email;
    std::string password;
    std::string role;
    std::string note;
};

class UserRepository {
private:
    std::string filename;

public:
    // Constructor nhận tên file
    UserRepository(std::string file) : filename(file) {}

    std::vector<User> getAll() {
        std::vector<User> users;
        std::ifstream file(filename);
        
        // Nếu không thấy file, in lỗi nhưng không crash chương trình
        if (!file.is_open()) {
            std::cerr << "[DATA ERROR] Khong tim thay file CSV tai: " << filename << std::endl;
            return users;
        }

        std::string line;
        bool isHeader = true;

        while (std::getline(file, line)) {
            // Xử lý lỗi BOM (ký tự lạ đầu file)
            if (line.size() > 3 && (unsigned char)line[0] == 0xEF && (unsigned char)line[1] == 0xBB && (unsigned char)line[2] == 0xBF) {
                line.erase(0, 3);
            }
            
            // Bỏ qua dòng tiêu đề
            if (isHeader) { isHeader = false; continue; }
            if (line.empty()) continue;

            std::stringstream ss(line);
            std::string segment;
            std::vector<std::string> seglist;

            while (std::getline(ss, segment, ',')) {
                seglist.push_back(segment);
            }

            // Đọc đủ 5 cột dữ liệu
            if (seglist.size() >= 5) {
                std::string pass = seglist[3];
                // Xóa ký tự xuống dòng (\r\n) để tránh lỗi so sánh mật khẩu
                pass.erase(std::remove(pass.begin(), pass.end(), '\r'), pass.end());
                pass.erase(std::remove(pass.begin(), pass.end(), '\n'), pass.end());
                
                std::string r = seglist[4];
                r.erase(std::remove(r.begin(), r.end(), '\r'), r.end());
                r.erase(std::remove(r.begin(), r.end(), '\n'), r.end());
                
                users.push_back({seglist[0], seglist[1], seglist[2], pass, r, ""});
            }
        }
        return users;
    }
};