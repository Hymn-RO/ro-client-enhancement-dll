using System;
using System.Runtime.InteropServices;
using System.Text;

namespace ROEnhancement
{
    /// <summary>
    /// C# wrapper for the RO Client Enhancement DLL
    /// </summary>
    public static class ROEnhancementAPI
    {
        private const string DLL_NAME = "ro_enhancement.dll";

        #region Core Functions

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_Init([MarshalAs(UnmanagedType.LPStr)] string launcher_token);

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_Shutdown();

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.LPStr)]
        public static extern string DLL_GetVersion();

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.LPStr)]
        public static extern string DLL_GetLastError();

        #endregion

        #region Update Management

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_CheckForUpdates();

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_ApplyPatch([MarshalAs(UnmanagedType.LPStr)] string patch_path);

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        public static extern int DLL_GetPatchProgress();

        #endregion

        #region Graphics

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_SetResolution(int width, int height, [MarshalAs(UnmanagedType.Bool)] bool fullscreen);

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_SetGraphicsQuality([MarshalAs(UnmanagedType.LPStr)] string preset);

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_EnableVSync([MarshalAs(UnmanagedType.Bool)] bool enable);

        #endregion

        #region AI Upscaling

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_RequestUpscale(
            [MarshalAs(UnmanagedType.LPStr)] string image_path,
            [MarshalAs(UnmanagedType.LPStr)] string preset,
            [MarshalAs(UnmanagedType.LPStr)] StringBuilder out_jobid,
            int out_len);

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_GetUpscaleStatus(
            [MarshalAs(UnmanagedType.LPStr)] string job_id,
            [MarshalAs(UnmanagedType.LPStr)] StringBuilder out_status,
            int status_len);

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_GetUpscaleResult(
            [MarshalAs(UnmanagedType.LPStr)] string job_id,
            [MarshalAs(UnmanagedType.LPStr)] StringBuilder out_path,
            int path_len);

        #endregion

        #region Discord

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        public static extern void DLL_SetDiscordPresence([MarshalAs(UnmanagedType.LPStr)] string stateJson);

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_InitDiscord();

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        public static extern void DLL_ShutdownDiscord();

        #endregion

        #region Security

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_EnableAntiCheat([MarshalAs(UnmanagedType.Bool)] bool enable);

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_PerformIntegrityCheck();

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_ReportSuspiciousActivity([MarshalAs(UnmanagedType.LPStr)] string activity);

        #endregion

        #region Configuration

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_LoadConfig([MarshalAs(UnmanagedType.LPStr)] string config_path);

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_SaveConfig([MarshalAs(UnmanagedType.LPStr)] string config_path);

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.Bool)]
        public static extern bool DLL_SetConfigValue(
            [MarshalAs(UnmanagedType.LPStr)] string key,
            [MarshalAs(UnmanagedType.LPStr)] string value);

        [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.LPStr)]
        public static extern string DLL_GetConfigValue([MarshalAs(UnmanagedType.LPStr)] string key);

        #endregion
    }

    /// <summary>
    /// High-level C# wrapper class for easier integration
    /// </summary>
    public class ROEnhancement : IDisposable
    {
        private bool _initialized = false;
        private bool _disposed = false;

        public bool Initialize(string launcherToken)
        {
            if (_initialized) return true;

            _initialized = ROEnhancementAPI.DLL_Init(launcherToken);
            return _initialized;
        }

        public void Shutdown()
        {
            if (!_initialized) return;

            ROEnhancementAPI.DLL_Shutdown();
            _initialized = false;
        }

        public string GetVersion()
        {
            return ROEnhancementAPI.DLL_GetVersion();
        }

        public string GetLastError()
        {
            return ROEnhancementAPI.DLL_GetLastError();
        }

        public bool SetResolution(int width, int height, bool fullscreen)
        {
            return ROEnhancementAPI.DLL_SetResolution(width, height, fullscreen);
        }

        public bool SetGraphicsQuality(string preset)
        {
            return ROEnhancementAPI.DLL_SetGraphicsQuality(preset);
        }

        public string RequestUpscale(string imagePath, string preset)
        {
            var jobId = new StringBuilder(256);
            bool success = ROEnhancementAPI.DLL_RequestUpscale(imagePath, preset, jobId, jobId.Capacity);
            return success ? jobId.ToString() : null;
        }

        public void SetDiscordPresence(object state)
        {
            string json = System.Text.Json.JsonSerializer.Serialize(state);
            ROEnhancementAPI.DLL_SetDiscordPresence(json);
        }

        public bool EnableAntiCheat(bool enable)
        {
            return ROEnhancementAPI.DLL_EnableAntiCheat(enable);
        }

        public void Dispose()
        {
            Dispose(true);
            GC.SuppressFinalize(this);
        }

        protected virtual void Dispose(bool disposing)
        {
            if (!_disposed)
            {
                if (disposing)
                {
                    Shutdown();
                }
                _disposed = true;
            }
        }

        ~ROEnhancement()
        {
            Dispose(false);
        }
    }
}