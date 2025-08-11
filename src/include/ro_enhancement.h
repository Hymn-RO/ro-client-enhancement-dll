#pragma once

#include <windows.h>
#include <string>
#include <memory>

// Version information
#define RO_ENHANCEMENT_VERSION_MAJOR 1
#define RO_ENHANCEMENT_VERSION_MINOR 0
#define RO_ENHANCEMENT_VERSION_PATCH 0

// Export macros
#ifdef RO_ENHANCEMENT_EXPORTS
#define RO_API __declspec(dllexport)
#else
#define RO_API __declspec(dllimport)
#endif

// C API exports
extern "C" {
    // Core initialization and shutdown
    RO_API bool DLL_Init(const char* launcher_token);
    RO_API bool DLL_Shutdown();
    RO_API const char* DLL_GetVersion();
    RO_API const char* DLL_GetLastError();

    // Update and patch management
    RO_API bool DLL_CheckForUpdates();
    RO_API bool DLL_ApplyPatch(const char* patch_path);
    RO_API int DLL_GetPatchProgress();

    // Graphics and display
    RO_API bool DLL_SetResolution(int width, int height, bool fullscreen);
    RO_API bool DLL_SetGraphicsQuality(const char* preset);
    RO_API bool DLL_EnableVSync(bool enable);

    // AI Upscaling
    RO_API bool DLL_RequestUpscale(const char* image_path, const char* preset, char* out_jobid, int out_len);
    RO_API bool DLL_GetUpscaleStatus(const char* job_id, char* out_status, int status_len);
    RO_API bool DLL_GetUpscaleResult(const char* job_id, char* out_path, int path_len);

    // Discord Rich Presence
    RO_API void DLL_SetDiscordPresence(const char* stateJson);
    RO_API bool DLL_InitDiscord();
    RO_API void DLL_ShutdownDiscord();

    // Anti-cheat and security
    RO_API bool DLL_EnableAntiCheat(bool enable);
    RO_API bool DLL_PerformIntegrityCheck();
    RO_API bool DLL_ReportSuspiciousActivity(const char* activity);

    // Configuration
    RO_API bool DLL_LoadConfig(const char* config_path);
    RO_API bool DLL_SaveConfig(const char* config_path);
    RO_API bool DLL_SetConfigValue(const char* key, const char* value);
    RO_API const char* DLL_GetConfigValue(const char* key);
}

// C++ API namespace
namespace ROEnhancement {
    // Forward declarations
    class Core;
    class SecurityManager;
    class NetworkManager;
    class ConfigManager;

    // Main enhancement core class
    class Core {
    public:
        static Core& Instance();
        
        bool Initialize(const std::string& launcher_token);
        void Shutdown();
        
        bool IsInitialized() const { return m_initialized; }
        std::string GetVersion() const;
        std::string GetLastError() const { return m_lastError; }

    private:
        Core() = default;
        ~Core() = default;
        Core(const Core&) = delete;
        Core& operator=(const Core&) = delete;

        bool m_initialized = false;
        std::string m_lastError;
        
        std::unique_ptr<SecurityManager> m_security;
        std::unique_ptr<NetworkManager> m_network;
        std::unique_ptr<ConfigManager> m_config;
    };
}