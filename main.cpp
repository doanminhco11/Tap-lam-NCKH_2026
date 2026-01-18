#include "httplib.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

// Import ViewModel
#include "viewmodels/DashboardVM.h"

// ==========================================
// 1. MODEL (USER & REPOSITORY)
// ==========================================
struct User {
    std::string stt, name, email, password, role, note;
};

class UserRepository {
private:
    std::string filename;
public:
    UserRepository(std::string file) : filename(file) {}

    std::vector<User> getAll() {
        std::vector<User> users;
        std::ifstream file(filename);
        if (!file.is_open()) return users;

        std::string line;
        bool isHeader = true;
        while (std::getline(file, line)) {
            if (line.size() > 3 && (unsigned char)line[0] == 0xEF && (unsigned char)line[1] == 0xBB && (unsigned char)line[2] == 0xBF) line.erase(0, 3);
            if (isHeader) { isHeader = false; continue; }
            if (line.empty()) continue;

            std::stringstream ss(line);
            std::string segment;
            std::vector<std::string> seglist;
            while (std::getline(ss, segment, ',')) seglist.push_back(segment);

            if (seglist.size() >= 5) {
                std::string p = seglist[3];
                p.erase(std::remove(p.begin(), p.end(), '\r'), p.end());
                p.erase(std::remove(p.begin(), p.end(), '\n'), p.end());
                
                std::string r = seglist[4];
                r.erase(std::remove(r.begin(), r.end(), '\r'), r.end());
                r.erase(std::remove(r.begin(), r.end(), '\n'), r.end());
                
                users.push_back({seglist[0], seglist[1], seglist[2], p, r, ""});
            }
        }
        return users;
    }
};

// ==========================================
// 2. VIEWMODELS
// ==========================================
class AuthViewModel {
private:
    UserRepository& repo;
public:
    AuthViewModel(UserRepository& r) : repo(r) {}

    std::string attemptLogin(std::string role, std::string email, std::string password) {
        auto users = repo.getAll();
        for (const auto& u : users) {
            if (u.email == email && u.password == password && u.role == role) {
                std::string redirect = "/dashboard"; 
                return "{\"status\":\"success\", \"redirect\":\"" + redirect + "\", \"name\":\"" + u.name + "\", \"role\":\"" + u.role + "\"}";
            }
        }
        return "{\"status\":\"fail\"}";
    }
};

// ==========================================
// 3. UTILS
// ==========================================
std::string readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return "";
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::string extractJsonValue(const std::string& json, const std::string& key) {
    std::string searchKey = "\"" + key + "\":";
    size_t startPos = json.find(searchKey);
    if (startPos == std::string::npos) return "";
    startPos += searchKey.length();
    while (json[startPos] == ' ' || json[startPos] == '"') startPos++;
    size_t endPos = json.find("\"", startPos);
    if (endPos == std::string::npos) endPos = json.find("}", startPos);
    return json.substr(startPos, endPos - startPos);
}

// ==========================================
// 4. MAIN SERVER
// ==========================================
int main() {
    httplib::Server svr;

    // --- KHỞI TẠO CÁC MODULE ---
    UserRepository userRepo("www/users.csv"); 
    AuthViewModel authVM(userRepo);
    DashboardVM dashboardVM; 

    std::cout << "--- CardioCare 2000 Server v3.40 (Nested Folder Fix) ---" << std::endl;
    std::cout << "Running at: http://localhost:8080" << std::endl;

    // Route cơ bản
    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        std::string html = readFile("www/index.html");
        res.set_content(html.empty() ? "<h1>Missing www/index.html</h1>" : html, "text/html");
    });

    svr.Post("/api/login", [&](const httplib::Request& req, httplib::Response& res) {
        std::string r = extractJsonValue(req.body, "role");
        std::string u = extractJsonValue(req.body, "u");
        std::string p = extractJsonValue(req.body, "p");
        res.set_content(authVM.attemptLogin(r, u, p), "application/json; charset=utf-8");
    });

    svr.Get("/dashboard", [&](const httplib::Request& req, httplib::Response& res) {
        dashboardVM.GetDashboardView(req, res);
    });

    svr.Get("/api/monitor/status", [&](const httplib::Request& req, httplib::Response& res) {
        dashboardVM.GetDeviceStatus(req, res);
    });

    // --- STATIC FILES ---
    svr.Get("/logo.png", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/logo.png", std::ios::binary);
        if (file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "image/png"); } else { res.status = 404; }
    });

    svr.Get("/panel.png", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/panel.png", std::ios::binary); 
        if (file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "image/png"); } else { res.status = 404; }
    });

    svr.Get("/backround digital.webp", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/backround digital.webp", std::ios::binary); 
        if (file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "image/webp"); } else { res.status = 404; }
    });

    svr.Get("/manual.pdf", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/manual.pdf", std::ios::binary); 
        if (file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "application/pdf"); } else { res.status = 404; }
    });

    // --- JS Libs (ThreeJS cũ cho Unity/Dashboard cũ) ---
    svr.Get("/js/three.min.js", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/js/three.min.js", std::ios::binary);
        if (file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "application/javascript"); } else { res.status = 404; }
    });
    svr.Get("/js/OrbitControls.js", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/js/OrbitControls.js", std::ios::binary);
        if (file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "application/javascript"); } else { res.status = 404; }
    });

    // =========================================================
    // 👇 ROUTE CHO DFLIP (CẤU TRÚC THƯ MỤC MỚI THEO ẢNH) 👇
    // =========================================================
    
    // 1. CSS (Nằm trong www/dflip/css/)
    svr.Get("/dflip/css/dflip.min.css", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/dflip/css/dflip.min.css", std::ios::binary);
        if(file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "text/css"); } 
        else { 
            // Fallback: Thử tìm ở thư mục gốc dflip nếu không thấy trong css
            std::ifstream file2("www/dflip/dflip.min.css", std::ios::binary);
            if(file2) { std::stringstream buffer; buffer << file2.rdbuf(); res.set_content(buffer.str(), "text/css"); }
            else res.status = 404; 
        }
    });

    svr.Get("/dflip/css/themify-icons.min.css", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/dflip/css/themify-icons.min.css", std::ios::binary);
        if(file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "text/css"); } 
        else { 
             std::ifstream file2("www/dflip/themify-icons.min.css", std::ios::binary);
             if(file2) { std::stringstream buffer; buffer << file2.rdbuf(); res.set_content(buffer.str(), "text/css"); }
             else res.status = 404; 
        }
    });

    // 2. Main JS (Nằm trong www/dflip/js/)
    svr.Get("/dflip/js/dflip.min.js", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/dflip/js/dflip.min.js", std::ios::binary);
        if(file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "application/javascript"); } 
        else { res.status = 404; }
    });

    // 3. Libs (Nằm trong www/dflip/js/libs/)
    // jQuery
    svr.Get("/dflip/js/libs/jquery.min.js", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/dflip/js/libs/jquery.min.js", std::ios::binary);
        if(file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "application/javascript"); } 
        else { res.status = 404; }
    });

    // Three.min.js (Của dFlip)
    svr.Get("/dflip/js/libs/three.min.js", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/dflip/js/libs/three.min.js", std::ios::binary);
        if(file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "application/javascript"); } 
        else { res.status = 404; }
    });

    // Mockup
    svr.Get("/dflip/js/libs/mockup.min.js", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/dflip/js/libs/mockup.min.js", std::ios::binary);
        if(file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "application/javascript"); } 
        else { res.status = 404; }
    });

    // PDF Core
    svr.Get("/dflip/js/libs/pdf.min.js", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/dflip/js/libs/pdf.min.js", std::ios::binary);
        if(file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "application/javascript"); } 
        else { res.status = 404; }
    });

    // PDF Worker
    svr.Get("/dflip/js/libs/pdf.worker.min.js", [](const httplib::Request&, httplib::Response& res) {
        std::ifstream file("www/dflip/js/libs/pdf.worker.min.js", std::ios::binary);
        if(file) { std::stringstream buffer; buffer << file.rdbuf(); res.set_content(buffer.str(), "application/javascript"); } 
        else { res.status = 404; }
    });

    // Mount thư mục chứa model 3D
    svr.set_mount_point("/unity3d", "./www/unity3d");

    svr.listen("0.0.0.0", 8080);
}