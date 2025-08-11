#pragma once

#include <string>
#include <functional>
#include <memory>

namespace ROEnhancement {
    
    struct HttpResponse {
        int status_code;
        std::string body;
        std::string headers;
    };

    class NetworkManager {
    public:
        NetworkManager();
        ~NetworkManager();

        bool Initialize();
        void Shutdown();

        // HTTP operations
        HttpResponse Get(const std::string& url, const std::string& headers = "");
        HttpResponse Post(const std::string& url, const std::string& data, const std::string& headers = "");
        
        // File operations
        bool DownloadFile(const std::string& url, const std::string& output_path, 
                         std::function<void(double)> progress_callback = nullptr);
        
        // Update operations
        bool CheckForUpdates();
        bool DownloadPatch(const std::string& patch_id, const std::string& output_path);
        
        // Upscaling operations
        std::string RequestUpscale(const std::string& image_path, const std::string& preset);
        std::string GetUpscaleStatus(const std::string& job_id);
        bool DownloadUpscaleResult(const std::string& job_id, const std::string& output_path);

    private:
        struct Impl;
        std::unique_ptr<Impl> m_impl;
    };
}