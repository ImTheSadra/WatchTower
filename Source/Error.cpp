#include "WatchTower.h"

namespace WT{
    WatchTower::Exception::Exception(
        const char* file, int line,
        std::string content, const char* function
    ){
        std::stringstream oss;
        oss << "[Where]\t" << file << ":" << line << "\n"
            << "[Func]\t" << function << "\n"
            << "[Desc]\t" << content;

        whatBuffer = oss.str();
    }

    WatchTower::Exception::Exception(
        std::string content
    ){
        whatBuffer = content;
    }

    #ifdef _WIN32
    WatchTower::Exception::Exception(
        const char* file, int line, HRESULT hr, const char* function
    ){
        std::stringstream oss;
        oss << "[Where]\t" << file << ":" << line << "\n"
            << "[Func]\t" << function << "\n"
            << "[Desc]\t" << Translate(hr);

        whatBuffer = oss.str();
    }

    WatchTower::Exception::Exception(HRESULT hr){
        whatBuffer = Translate(hr);
    }
    #endif

    #ifdef _DX
    WatchTower::Exception::DXInfo WatchTower::Exception::checkInfo(ID3D11Device* device){
        std::stringstream oss;

        #ifdef _DEBUG
        ID3D11InfoQueue *infoQueue = nullptr;
        auto ehr = device->QueryInterface(__uuidof(ID3D11InfoQueue), (void **)&infoQueue);
        UINT64 numMessages;
        if (SUCCEEDED(ehr))
        {
            numMessages = infoQueue->GetNumStoredMessages();
            for (UINT64 i = 0; i < numMessages; ++i)
            {
                SIZE_T messageLength = 0;
                infoQueue->GetMessage(i, nullptr, &messageLength);
                D3D11_MESSAGE *message = (D3D11_MESSAGE *)malloc(messageLength);
                infoQueue->GetMessage(i, message, &messageLength);

                oss << message->pDescription << "\n";
                free(message);
            }
            infoQueue->ClearStoredMessages();
            infoQueue->Release();

            return {oss.str(), numMessages > 0};
        }
        #endif

        return {"", false};
    }

    WatchTower::Exception::DXInfo WatchTower::Exception::checkInfo(HRESULT hr, ID3D11Device* device){
        std::stringstream oss;

        if(FAILED(hr)){
            oss << "[HR]\t" << Translate(hr) << "\n";
        }

        #ifdef _DEBUG
        if (hr == DXGI_ERROR_DEVICE_REMOVED)
        {
            oss << "\nDevice removed -> " << device->GetDeviceRemovedReason();
            return {oss.str(), true};
        }
        
        ID3D11InfoQueue *infoQueue = nullptr;
        auto ehr = device->QueryInterface(__uuidof(ID3D11InfoQueue), (void **)&infoQueue);
        UINT64 numMessages;
        if (SUCCEEDED(ehr))
        {
            numMessages = infoQueue->GetNumStoredMessages();
            for (UINT64 i = 0; i < numMessages; ++i)
            {
                SIZE_T messageLength = 0;
                infoQueue->GetMessage(i, nullptr, &messageLength);
                D3D11_MESSAGE *message = (D3D11_MESSAGE *)malloc(messageLength);
                infoQueue->GetMessage(i, message, &messageLength);

                oss << message->pDescription << "\n";
                free(message);
            }
            infoQueue->ClearStoredMessages();
            infoQueue->Release();

            return {oss.str(), FAILED(hr)};
        }
        #endif

        return {oss.str(), FAILED(hr)};
    }

    WatchTower::Exception::Exception(
        const char* file, int line, HRESULT hr, ID3D11Device* device, const char* function
    ){
        std::ostringstream oss;
        oss << "[Where]\t" << file << ":" << line << "\n"
            << "[Func]\t" << function << "\n"
            << "[Desc]\t" << Translate(hr);

        #ifdef _DEBUG
        if (hr == DXGI_ERROR_DEVICE_REMOVED)
        {
            oss << "\nDevice removed -> " << device->GetDeviceRemovedReason();
            whatBuffer = oss.str();
            return;
        }

        auto data = checkInfo(device);
        if(data.hasError){
            oss << data.info;
        }
        #endif

        whatBuffer = oss.str();
    }
    #endif

    const char* WatchTower::Exception::what() const noexcept {
        return whatBuffer.c_str();
    }

    void WatchTower::Exception::Show(){
        #ifdef _DEBUG
        std::cerr << "[=========Error==========]\n" << whatBuffer << "\n[========================]\n";
        #endif

        // WT::ShowMessage("WatchTower - Error", whatBuffer.c_str());
    }

    #ifdef _WIN32
    std::string WatchTower::Exception::Translate(HRESULT hr){
        LPWSTR wideMsgBuffer = nullptr;
    
        DWORD msgSize = FormatMessageW(
            FORMAT_MESSAGE_ALLOCATE_BUFFER |
            FORMAT_MESSAGE_FROM_SYSTEM |
            FORMAT_MESSAGE_IGNORE_INSERTS,
            nullptr, hr,
            MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
            (LPWSTR)&wideMsgBuffer, 0, nullptr
        );

        std::stringstream oss;

        if (msgSize != 0 && wideMsgBuffer != nullptr) {
            int bufferSize = WideCharToMultiByte(CP_UTF8, 0, wideMsgBuffer, -1, nullptr, 0, nullptr, nullptr);
            
            if (bufferSize > 0) {
                std::string narrowMsg(bufferSize - 1, '\0');
                WideCharToMultiByte(CP_UTF8, 0, wideMsgBuffer, -1, &narrowMsg[0], bufferSize, nullptr, nullptr);
                oss << narrowMsg;
            } else {
                oss << "Failed to convert error message";
            }
            
            LocalFree(wideMsgBuffer);
        } else {
            oss << "Unknown HR\t" << std::hex << hr << "\t(" << std::dec << hr << ")";
        }

        return oss.str();
    }
    #endif

    #ifdef _GL
    WatchTower::Exception::Exception(GLenum error){
        whatBuffer = GLTranslate(error);
    }

    WatchTower::Exception::Exception(const char* file, int line, GLenum error, const char* function){
        std::stringstream oss;
        oss << GLTranslate(error) << "\n"
            << "[Where]\t" << file << ":" << line << "\n"
            << "[Func]\t" << function;

        whatBuffer = oss.str();
    }

    std::string WatchTower::Exception::GLTranslate(GLenum error) {
        std::stringstream oss;
        oss << "[OpenGL Error]\t0x" << std::hex << error << std::dec << "\n[Type]\t";
        
        switch(error) {
            case GL_NO_ERROR:
                oss << "GL_NO_ERROR - No error has been recorded.";
                break;
            
            #ifdef GL_INVALID_ENUM
            case GL_INVALID_ENUM:
                oss << "GL_INVALID_ENUM\n";
                oss << "\tDescription: An unacceptable value was specified for an enumerated argument.\n";
                oss << "\tCommon causes:\n";
                oss << "\t\t- Using an invalid enum constant (e.g., GL_BACK_LEFT with a single-buffered context)\n";
                oss << "\t\t- Passing an incorrect buffer type to glDrawBuffers\n";
                oss << "\t\t- Using a texture target that doesn't match the texture's original target\n";
                oss << "\tDebugging: Check the argument that expects a specific enum from the OpenGL specification.";
                break;
            #endif
            
            #ifdef GL_INVALID_VALUE
            case GL_INVALID_VALUE:
                oss << "GL_INVALID_VALUE\n";
                oss << "\tDescription: A numeric argument is out of range (e.g., negative index, exceeding array bounds).\n";
                oss << "\tCommon causes:\n";
                oss << "\t\t- Passing a negative width/height to glViewport or glScissor\n";
                oss << "\t\t- Using an attribute index >= GL_MAX_VERTEX_ATTRIBS\n";
                oss << "\t\t- Specifying a texture level that exceeds the maximum mipmap level\n";
                oss << "\tDebugging: Validate all integer parameters against documented limits (e.g., GL_MAX_*).";
                break;
            #endif
                
            #ifdef GL_INVALID_OPERATION
            case GL_INVALID_OPERATION:
                oss << "GL_INVALID_OPERATION\n";
                oss << "\tDescription: The requested operation is not allowed in the current state.\n";
                oss << "\tCommon causes:\n";
                oss << "\t\t- Calling glUseProgram while a program is currently in use and not detached properly\n";
                oss << "\t\t- Attempting to read from a framebuffer that is incomplete\n";
                oss << "\t\t- Modifying a buffer object while it is mapped\n";
                oss << "\t\t- Using glDrawElements without binding a valid element array buffer\n";
                oss << "\tDebugging: Verify state machine order (e.g., shader program bound, buffers initialized).";
                break;
            #endif

            #ifdef GL_OUT_OF_MEMORY    
            case GL_OUT_OF_MEMORY:
                oss << "GL_OUT_OF_MEMORY\n";
                oss << "\tDescription: OpenGL has run out of memory (GPU or driver heap).\n";
                oss << "\tCommon causes:\n";
                oss << "\t\t- Allocating extremely large textures or buffers\n";
                oss << "\t\t- Memory leaks (not deleting GL objects)\n";
                oss << "\t\t- Driver limitations or bugs\n";
                oss << "\tDebugging: Reduce resource usage, check for missing glDelete* calls, restart application.";
                break;
            #endif
                
            #ifdef GL_INVALID_FRAMEBUFFER_OPERATION
            case GL_INVALID_FRAMEBUFFER_OPERATION:
                oss << "GL_INVALID_FRAMEBUFFER_OPERATION\n";
                oss << "\tDescription: The framebuffer object is not complete for read/write operations.\n";
                oss << "\tCommon causes:\n";
                oss << "\t\t- Framebuffer attachment missing or incompatible format\n";
                oss << "\t\t- Missing renderbuffer storage or texture mipmap level\n";
                oss << "\t\t- Draw/read buffers not set correctly\n";
                oss << "\tDebugging: Call glCheckFramebufferStatus to see why the FBO is incomplete.";
                break;
            #endif
                
            #ifdef GL_STACK_OVERFLOW
            case GL_STACK_OVERFLOW:
                oss << "GL_STACK_OVERFLOW - Matrix stack overflow (deprecated). Avoid using deprecated matrix functions.";
                break;
            #endif

            #ifdef GL_STACK_UNDERFLOW
            case GL_STACK_UNDERFLOW:
                oss << "GL_STACK_UNDERFLOW - Matrix stack underflow (deprecated).";
                break;
            #endif

            #ifdef GL_CONTEXT_LOST
            case GL_CONTEXT_LOST:
                oss << "GL_CONTEXT_LOST\n";
                oss << "\tDescription: The GPU context has been lost (e.g., display reset, driver crash).\n";
                oss << "\tAction: The application must reinitialize OpenGL context and all resources.";
                break;
            #endif
                
            default:
                oss << "UNKNOWN ERROR CODE (0x" << std::hex << error << std::dec << ")";
                break;
        }

        return oss.str();
    }

    #endif
};