#pragma once
#include <string>
#include <map>
#include <fstream>
#include <sstream>

class Properties {
    std::map<std::string, std::string> m;
public:
    void load(const std::string& file) {
        std::ifstream f(file);
        std::string l;
        while (std::getline(f, l)) {
            if (l.empty() || l[0] == '#') continue;
            size_t eq = l.find('=');
            if (eq != std::string::npos) {
                m[l.substr(0, eq)] = l.substr(eq + 1);
            }
        }
    }

    double getDouble(const std::string& k, double def) const {
        auto it = m.find(k);
        if (it != m.end()) {
            std::istringstream s(it->second);
            double v;
            if (s >> v) return v;
        }
        return def;
    }

    std::string get(const std::string& k, const std::string& def = "") const {
        auto it = m.find(k);
        return it != m.end() ? it->second : def;
    }
};