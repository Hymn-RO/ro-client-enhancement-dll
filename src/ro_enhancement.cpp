#include "ro_enhancement.h"
#include "security_manager.h"
#include "network_manager.h"
#include "config_manager.h"
#include <nlohmann/json.hpp>
#include <sstream>
#include <thread>

using json = nlohmann::json;

namespace ROEnhancement {
    
    Core& Core::Instance() {
        static Core instance;
        return instance;
    }

    bool Core::Initialize(const std::string& launcher_token) {
        if (m_initialized) {
            m_lastError = "Core already initialized";
            return false;
        }

        try {
            // Initialize security manager first
            m_security = std::make_unique<SecurityManager>();
            if (!m_security->Initialize(launcher_token)) {
                m_lastError = "Failed to initialize security manager";
                return false;
            }

            // Initialize network manager
            m_network = std::make_unique<NetworkManager>();
            if (!m_network->Initialize()) {
                m_lastError = "Failed to initialize network manager";
                return false;
            }

            // Initialize configuration manager
            m_config = std::make_unique<ConfigManager>();
            if (!m_config->Initialize()) {
                m_lastError = "Failed to initialize configuration manager";
                return false;
            }

            m_initialized = true;
            return true;
        }
        catch (const std::exception& ex) {
            m_lastError = "Initialization exception: " + std::string(ex.what());
            return false;
        }
    }

    void Core::Shutdown() {
        if (!m_initialized) return;

        m_config.reset();
        m_network.reset();
        m_security.reset();
        
        m_initialized = false;
    }

    std::string Core::GetVersion() const {
        std::ostringstream oss;
        oss << RO_ENHANCEMENT_VERSION_MAJOR << "." 
            << RO_ENHANCEMENT_VERSION_MINOR << "." 
            << RO_ENHANCEMENT_VERSION_PATCH;
        return oss.str();
    }
}

// C API Implementation
static std::string g_lastError;

extern "C" {

bool DLL_Init(const char* launcher_token) {
    if (!launcher_token) {
        g_lastError = "Invalid launcher token";
        return false;
    }
    
    return ROEnhancement::Core::Instance().Initialize(launcher_token);
}

bool DLL_Shutdown() {
    ROEnhancement::Core::Instance().Shutdown();
    return true;
}

const char* DLL_GetVersion() {
    static std::string version = ROEnhancement::Core::Instance().GetVersion();
    return version.c_str();
}

const char* DLL_GetLastError() {
    const auto& error = ROEnhancement::Core::Instance().GetLastError();
    if (!error.empty()) {
        return error.c_str();
    }
    return g_lastError.c_str();
}

bool DLL_CheckForUpdates() {
    // Implementation for update checking
    return true;
}

bool DLL_ApplyPatch(const char* patch_path) {
    if (!patch_path) {
        g_lastError = "Invalid patch path";
        return false;
    }
    // Implementation for patch application
    return true;
}

bool DLL_SetResolution(int width, int height, bool fullscreen) {
    if (width <= 0 || height <= 0) {
        g_lastError = "Invalid resolution parameters";
        return false;
    }
    // Implementation for resolution setting
    return true;
}

bool DLL_SetGraphicsQuality(const char* preset) {
    if (!preset) {
        g_lastError = "Invalid graphics preset";
        return false;
    }
    // Implementation for graphics quality setting
    return true;
}

bool DLL_RequestUpscale(const char* image_path, const char* preset, char* out_jobid, int out_len) {
    if (!image_path || !preset || !out_jobid || out_len <= 0) {
        g_lastError = "Invalid upscale parameters";
        return false;
    }
    // Implementation for upscale request
    std::string job_id = "job_" + std::to_string(GetTickCount64());
    strncpy_s(out_jobid, out_len, job_id.c_str(), _TRUNCATE);
    return true;
}

void DLL_SetDiscordPresence(const char* stateJson) {
    if (!stateJson) return;
    
    try {
        json state = json::parse(stateJson);
        // Implementation for Discord presence
    }
    catch (const std::exception& ex) {
        g_lastError = "Invalid Discord state JSON: " + std::string(ex.what());
    }
}

bool DLL_EnableAntiCheat(bool enable) {
    // Implementation for anti-cheat toggle
    return true;
}

} // extern "C"

// DLL Entry Point
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        break;
    case DLL_PROCESS_DETACH:
        ROEnhancement::Core::Instance().Shutdown();
        break;
    }
    return TRUE;
}