# RO Client Enhancement DLL

A comprehensive enhancement system for Ragnarok Online clients, providing advanced features while maintaining security and compatibility.

## 🌟 Features

- **Dynamic Graphics Control**: Resolution, quality settings, VSync
- **AI-Powered Upscaling**: Server-side image enhancement with queue management
- **Discord Rich Presence**: Real-time status updates
- **Secure Update System**: Delta patching with cryptographic verification
- **Anti-Cheat Protection**: Non-invasive integrity monitoring
- **Launcher Integration**: Token-based authentication and IPC security

## 🚀 Quick Start

### Prerequisites

- **Visual Studio 2022** with C++ development tools
- **CMake 3.20+**
- **vcpkg** package manager
- **.NET 6.0+** (for C# wrapper)

### Building

```bash
# Clone the repository
git clone https://github.com/Hymn-RO/ro-client-enhancement-dll.git
cd ro-client-enhancement-dll

# Setup vcpkg dependencies
vcpkg install

# Configure and build
cmake -B build -DCMAKE_TOOLCHAIN_FILE=vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
```

### Integration

#### C++ Integration
```cpp
#include "ro_enhancement.h"

// Initialize the DLL
if (!DLL_Init("your_launcher_token")) {
    std::cerr << "Failed to initialize: " << DLL_GetLastError() << std::endl;
    return false;
}

// Set resolution
DLL_SetResolution(1920, 1080, false);

// Request AI upscaling
char job_id[256];
if (DLL_RequestUpscale("image.png", "2x", job_id, sizeof(job_id))) {
    std::cout << "Upscale job started: " << job_id << std::endl;
}

// Cleanup
DLL_Shutdown();
```

#### C# Integration
```csharp
using ROEnhancement;

using var enhancement = new ROEnhancement();

// Initialize
if (!enhancement.Initialize("your_launcher_token")) {
    Console.WriteLine($"Failed to initialize: {enhancement.GetLastError()}");
    return;
}

// Set graphics settings
enhancement.SetResolution(1920, 1080, false);
enhancement.SetGraphicsQuality("high");

// Discord presence
enhancement.SetDiscordPresence(new {
    state = "In Game",
    details = "Prontera Field",
    large_image = "ro_logo"
});
```

## 🔧 Configuration

The DLL uses JSON configuration files for flexible customization:

```json
{
  "graphics": {
    "default_resolution": { "width": 1920, "height": 1080 },
    "quality_presets": {
      "ultra": {
        "texture_quality": "ultra",
        "effects_quality": "ultra",
        "shadow_quality": "high"
      }
    }
  },
  "api": {
    "base_url": "https://api.ro-enhancement.com/v1",
    "timeout": 30000
  }
}
```

## 🔒 Security

### Authentication Flow
1. Launcher obtains JWT token from authentication server
2. Token passed to DLL during initialization
3. All API calls include JWT in Authorization header
4. Token refreshed automatically before expiration

### Anti-Cheat System
- **Memory Integrity**: Periodic scanning of critical game memory
- **Process Monitoring**: Detection of suspicious applications
- **Behavioral Analysis**: Unusual input pattern detection
- **Cryptographic Verification**: All patches signed and verified

### IPC Security
- Named pipes with ACL restrictions
- Message encryption using libsodium
- Process identity verification
- Timeout-based session management

## 📡 API Integration

The system includes a comprehensive REST API for server-side operations:

### Update Management
```http
GET /api/patches/manifest
Authorization: Bearer <jwt_token>
```

### AI Upscaling
```http
POST /api/upscale
Content-Type: multipart/form-data
Authorization: Bearer <jwt_token>

--boundary
Content-Disposition: form-data; name="image"; filename="sprite.png"
Content-Type: image/png

[binary data]
--boundary
Content-Disposition: form-data; name="preset"

2x
--boundary--
```

## 🧪 Testing

```bash
# Run all tests
cd build
ctest -C Release --output-on-failure

# Run specific test category
ctest -C Release -R "Security.*"
```

## 📦 Deployment

### Distribution Package
The build system creates distribution packages containing:
- `ro_enhancement.dll` - Main DLL
- `ROEnhancementWrapper.dll` - .NET wrapper
- `config/` - Configuration templates
- `docs/` - API documentation

### Integration Checklist
- [ ] Configure API endpoints in `config/default.json`
- [ ] Set Discord application ID
- [ ] Configure JWT signing keys
- [ ] Set up anti-cheat reporting endpoints
- [ ] Test token authentication flow
- [ ] Verify patch signature validation

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit changes (`git commit -m 'Add amazing feature'`)
4. Push to branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🔗 Links

- [API Documentation](docs/api.html)
- [Security Guide](docs/security.md)
- [Integration Examples](examples/)
- [Discord Server](https://discord.gg/your-server)

## ⚠️ Important Notes

- **Never embed credentials** in client code
- **Always validate** server certificates in production
- **Implement proper** error handling and logging
- **Test thoroughly** before deploying to production
- **Monitor** anti-cheat logs for false positives