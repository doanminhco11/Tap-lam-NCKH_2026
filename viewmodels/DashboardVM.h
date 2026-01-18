#pragma once
#include "../httplib.h"
#include "../models/ECGDevice.h"
#include <string>
#include <sstream>
#include <iomanip>
#include <fstream>

class DashboardVM {
private:
    ECGDevice device;

public:
    void GetDeviceStatus(const httplib::Request& req, httplib::Response& res) {
        device.simulate();

        std::stringstream json;
        json << "{";
        json << "\"id\": \"" << device.id << "\",";
        json << "\"model\": \"" << device.model << "\",";
        json << "\"serial\": \"" << device.serialNumber << "\","; // Mới
        json << "\"location\": \"" << device.location << "\",";
        json << "\"status\": " << device.status << ",";
        json << "\"battery\": " << std::fixed << std::setprecision(1) << device.battery << ",";
        json << "\"temp\": " << std::fixed << std::setprecision(1) << device.temp << ",";
        json << "\"usageDay\": " << device.usageDay << ",";     // Mới
        json << "\"usageWeek\": " << device.usageWeek << ",";   // Mới
        json << "\"usageMonth\": " << device.usageMonth << ","; // Mới
        json << "\"heartRate\": " << device.heartRate;
        json << "}";

        res.set_content(json.str(), "application/json");
    }

    void GetDashboardView(const httplib::Request& req, httplib::Response& res) {
        std::ifstream file("www/dashboard.html");
        if (file) {
            std::stringstream buffer;
            buffer << file.rdbuf();
            res.set_content(buffer.str(), "text/html");
        } else {
            res.set_content("<h1>404 Not Found</h1>", "text/html");
        }
    }
};