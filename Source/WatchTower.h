#pragma once
#include <exception>
#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <memory> 
#include <unordered_map>
#include <mutex>

#ifdef _WIN32
#include <windows.h>
#endif

#ifdef _GL
#include <GL/gl.h>
#include <GL/glu.h>
#endif

#ifdef _DX
#include <d3d11.h>
#include <dxgi.h>
#endif

namespace WT {
    struct Code {
        bool failed = false;
        const char* function = nullptr;
        const char* content = nullptr;
        std::unique_ptr<Code> child = nullptr;
        
        Code() : failed(false), function(nullptr), content(nullptr) {}
        Code(bool failed, const char* func, const char* msg)
            : failed(failed), function(func), content(msg) {}
        Code(bool failed, const char* func, Code child)
            : failed(failed), function(func), child(std::make_unique<Code>(std::move(child))) {}
        
        static Code Succeed(const char* func = nullptr) {
            return Code(false, func, "ok");
        }
        
        static Code Fail(const char* func, const char* msg) {
            return Code(true, func, msg);
        }

        static Code Fail(const char* func, Code child) {
            return Code(true, func, std::move(child));
        }
        
        bool ok() const { return !failed; }
        explicit operator bool() const { return ok(); }
    };

    static void ShowMessage(const char* title, const char* content, bool isError = true);

    
    class WatchTower {
    public:
        // Get or create an instance by ID
        static WatchTower& Get(const std::string& id);

        // Backward compatibility
        static WatchTower& GetInstance() {
            return Get("default");
        }

        class Exception : public std::exception {
        public:
            Exception(const char* file, int line, std::string content, const char* function = "unknown");
            Exception(std::string content);

            #ifdef _WIN32
            Exception(HRESULT hr);
            Exception(const char* file, int line, HRESULT hr, const char* function = "unknown");
            #endif

            #ifdef _GL
            Exception(const char* file, int line, GLenum err, const char* function = "unknown");
            Exception(GLenum err);
            #endif

            #ifdef _DX
            struct DXInfo {
                std::string info;
                bool hasError = false;
            };

            static DXInfo checkInfo(ID3D11Device* device);
            static DXInfo checkInfo(HRESULT hr, ID3D11Device* device);

            Exception(const char* file, int line, HRESULT hr, ID3D11Device* device, const char* function = "unknown");
            #endif

            void Show();
            const char* what() const noexcept override;

            #ifdef _WIN32
            static std::string Translate(HRESULT hr);
            #endif

            #ifdef _GL
            static std::string GLTranslate(GLenum error);
            #endif

        private:
            mutable std::string whatBuffer;
        };

        void Log(std::string content, bool logo = true);
        void Warn(std::string content, bool logo = true);
        void Error(std::string content, bool logo = true);
        void Succeed(std::string content, bool logo = true);

        void Init();

        ~WatchTower();

        struct CmdOutput {
            enum class Type {
                Logging, Success_, Warning, GotError
            };

            Type type;
            std::string content;
        };

    private:
        WatchTower(const std::string& id) : id(id) {}

        std::vector<CmdOutput> outputs{};

        std::string id;

    };

};

#define WTC_SUCCESS WT::Code::Succeed(__FUNCTION__)
#define WTC_FAIL_MSG(why) WT::Code::Fail(__FUNCTION__, why)
#define WTC_FAIL_CHILD(child) WT::Code::Fail(__FUNCTION__, std::move(child))

// For backward compatibility with string literal usage
#define WTC_FAIL(why) WTC_FAIL_MSG(why)

#define WTC_PASS(expr) do { \
    WT::Code _code = (expr); \
    if (_code.failed) return WTC_FAIL_CHILD(std::move(_code)); \
} while(0)

#define WTC_TRY(expr) do { \
    WT::Code _code = (expr); \
    if (_code.failed) return WTC_FAIL_CHILD(std::move(_code)); \
} while(0)

// Compatibility macro for existing code that uses WT_SUCCESS
#define WT_SUCCESS WTC_SUCCESS

#define WT_Error(content) throw WT::WatchTower::Exception(__FILE__, __LINE__, content, __FUNCTION__)
#define WT_Error_Message(content) throw WT::WatchTower::Exception(content)
#define WT_SDLError() throw WT::WatchTower::Exception(__FILE__, __LINE__, SDL_GetError(), __FUNCTION__)

#define WT_CheckWTC(code) do { \
    WT::Code _code = (code); \
    if (_code.failed) { \
        const WT::Code* _current = &_code; \
        std::stringstream _oss; \
        _oss << (_current->function ? _current->function : "unknown"); \
        while (_current->child != nullptr) { \
            _current = _current->child.get(); \
            _oss << " => " << (_current->function ? _current->function : "unknown"); \
        } \
        throw WT::WatchTower::Exception(__FILE__, __LINE__, \
            (_current->content ? _current->content : "unknown error"), \
            _oss.str().c_str()); \
    } \
} while(0)

#ifdef _WIN32
#define WT_CheckHR(hr) if (FAILED(hr)) throw WT::WatchTower::Exception(__FILE__, __LINE__, static_cast<HRESULT>(hr), __FUNCTION__)
#define WT_CheckJHR(hr) if (FAILED(hr)) throw WT::WatchTower::Exception(hr)
#define WT_CheckLHR() WT_CheckHR(GetLastError())
#define WTC_CheckHR(hr) \
    if(FAILED(hr)) {    \
        return WTC_FAIL_MSG(WT::WatchTower::Exception::Translate(hr).c_str()); \
    }
#endif

#ifdef _GL
#define WT_CheckGL(err) \
    if (err != GL_NO_ERROR) \
        throw WT::WatchTower::Exception(__FILE__, __LINE__, static_cast<GLenum>(err), __FUNCTION__)

#define WT_CheckJGL(err) \
    if (err != GL_NO_ERROR) \
        throw WT::WatchTower::Exception(err)

#define WT_CheckLGL() \
    do { \
        GLenum err = glGetError(); \
        if (err != GL_NO_ERROR) \
            throw WT::WatchTower::Exception(__FILE__, __LINE__, err, __FUNCTION__); \
    } while(0)

#define WT_CheckLGL_Log() \
    do { \
        GLenum err = glGetError(); \
        if (err != GL_NO_ERROR) { \
            std::stringstream ss; \
            ss << "OpenGL error: 0x" << std::hex << err; \
            WT::WatchTower::GetInstance().Error(ss.str()); \
        } \
    } while(0)

#define WTC_CheckGL(err) \
    if (err != GL_NO_ERROR) \
        return WTC_FAIL(WT::WatchTower::Exception::GLTranslate(err).c_str()); 

#define WTC_CheckLGL() WTC_CheckGL(glGetError())
#endif

#ifdef _DX
#define GFXWTC_Check(hr) \
    if(FAILED(hr)) { \
        std::string _msg = WT::WatchTower::Exception::Translate(hr); \
        return WTC_FAIL(_msg.c_str()); \
    }

#define GFXWTC_CheckAll(hr, devicePtr) \
    if(FAILED(hr)) { \
        auto info = WT::WatchTower::Exception::checkInfo(hr, devicePtr); \
        return WTC_FAIL(info.hasError ? info.info.c_str() : WT::WatchTower::Exception::Translate(hr).c_str()); \
    }

#define GFXWTC_CheckBD(devicePtr) \
    do { \
        auto info = WT::WatchTower::Exception::checkInfo(devicePtr); \
        if (info.hasError) \
            return WTC_FAIL(info.info.c_str()); \
    } while(0)

#define GFXWTC_CheckInfo() GFXWTC_CheckBD(device.Get())

#define GFX_Check(hr) \
    if (FAILED(hr)) \
        throw WT::WatchTower::Exception(__FILE__, __LINE__, hr, device.Get(), __FUNCTION__)

#define GFX_CheckAll(hr, devicePtr) \
    do { \
        if (FAILED(hr)) \
            throw WT::WatchTower::Exception(__FILE__, __LINE__, hr, devicePtr, __FUNCTION__); \
    } while(0)

#define GFX_CheckBD(devicePtr) \
    do { \
        auto info = WT::WatchTower::Exception::checkInfo(devicePtr); \
        if (info.hasError) \
            throw WT::WatchTower::Exception(__FILE__, __LINE__, info.info); \
    } while(0)

#define GFX_CheckInfo() GFX_CheckBD(device.Get())
#endif