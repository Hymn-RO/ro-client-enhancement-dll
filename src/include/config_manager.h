#pragma once

#include <string>
#include <memory>
#include <nlohmann/json.hpp>

namespace ROEnhancement {
    
    class ConfigManager {
    public:
        ConfigManager();
        ~ConfigManager();

        bool Initialize();
        void Shutdown();

        // Configuration loading/saving
        bool LoadConfig(const std::string& config_path = "");
        bool SaveConfig(const std::string& config_path = "");
        
        // Value accessors
        template<typename T>
        T GetValue(const std::string& key, const T& default_value = T{});
        
        template<typename T>
        void SetValue(const std::string& key, const T& value);
        
        // Specialized accessors
        std::string GetString(const std::string& key, const std::string& default_value = "");
        int GetInt(const std::string& key, int default_value = 0);
        bool GetBool(const std::string& key, bool default_value = false);
        double GetDouble(const std::string& key, double default_value = 0.0);

        void SetString(const std::string& key, const std::string& value);
        void SetInt(const std::string& key, int value);
        void SetBool(const std::string& key, bool value);
        void SetDouble(const std::string& key, double value);

    private:
        nlohmann::json m_config;
        std::string m_config_path;
    };
}