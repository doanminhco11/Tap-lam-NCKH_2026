#pragma once
#include <string>
#include <cstdlib>

struct ECGDevice {
    std::string id = "ECG-VN-2026";
    std::string model = "CardioCare 2000";
    std::string serialNumber = "SN-9988-XYZ"; // Mới
    std::string location = "Phong Hoi Suc - Tang 3";
    
    // 0: Off (Xám), 1: Normal (Xanh), 2: Warning (Vàng), 3: Error (Đỏ)
    int status = 1; 
    
    double battery = 98.5;  
    double temp = 36.5;     
    int heartRate = 75;     

    // Thống kê số lần đo (Mới)
    int usageDay = 12;
    int usageWeek = 84;
    int usageMonth = 320;

    void simulate() {
        if (battery > 5.0) battery -= 0.05;
        temp = 36.0 + (std::rand() % 20) / 10.0;
        heartRate = 60 + (std::rand() % 41);

        // Logic đổi màu trạng thái
        if (battery <= 0) status = 0; // Off
        else if (temp > 37.8 || battery < 20.0) status = 2; // Warning
        else if (battery < 5.0) status = 3; // Error
        else status = 1; // Good
        
        // Giả lập tăng số lần đo ngẫu nhiên
        if (std::rand() % 100 == 0) usageDay++;
    }
};