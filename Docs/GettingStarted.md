# Getting Started

Welcome to **WatchTower**.

WatchTower is the diagnostics and error management library used by **Pengine**. It provides a unified interface for logging, error reporting, exception handling, and recoverable error propagation.

This guide covers the basic setup and introduces the most common features you'll use in your project.

---

# Requirements

- C++17 or newer
- CMake 3.16+
- A supported compiler
  - MSVC
  - GCC
  - Clang

Graphics API support is optional.

| API | CMake Option |
|------|--------------|
| OpenGL | `USE_GL` |
| DirectX 11 | `USE_DX` |

---

# Building

Add WatchTower to your project:

```cmake
add_subdirectory(WatchTower)

target_link_libraries(
    YourProject
    PRIVATE WT
)
```

If your project uses OpenGL:

```cmake
-DUSE_GL=ON
```

For DirectX 11:

```cmake
-DUSE_DX=ON
```

Only one graphics backend should be enabled.

---

# Including WatchTower

```cpp
#include <WT/WatchTower.hpp>
```

(Replace the include path with the one used by your project.)

---

# Initializing

WatchTower is implemented as a singleton.

Initialize it once during application startup.

```cpp
WT::WatchTower::GetInstance().Init();
```

After initialization, the logger is ready to receive messages.

---

# Logging Messages

WatchTower provides four logging functions.

```cpp
auto& wt = WT::WatchTower::GetInstance();

wt.Log("Loading assets...");
wt.Warn("Missing optional texture.");
wt.Error("Failed to create renderer.");
wt.Succeed("Initialization completed.");
```

These functions are useful for displaying diagnostic information during development and debugging.

---

# Returning Success

Functions that may fail should return `WT::Code`.

A successful operation returns:

```cpp
WT::Code Initialize()
{
    ...

    return WTC_SUCCESS;
}
```

---

# Returning Errors

When an operation cannot continue, return a failure with a descriptive message.

```cpp
WT::Code LoadTexture()
{
    if(!Exists())
        return WTC_FAIL("Texture file not found");

    return WTC_SUCCESS;
}
```

The returned value contains both the error message and the function where it originated.

---

# Propagating Errors

Most functions simply call other functions.

Instead of manually checking every result, use `WTC_PASS`.

```cpp
WT::Code InitializeRenderer()
{
    WTC_PASS(CreateDevice());
    WTC_PASS(CreateSwapchain());
    WTC_PASS(CreateShaders());

    return WTC_SUCCESS;
}
```

If one function fails, the failure is automatically propagated to the caller.

---

# Throwing Exceptions

For unrecoverable failures, use `WT_Error`.

```cpp
if(window == nullptr)
{
    WT_Error("Failed to create application window.");
}
```

WatchTower automatically records:

- Source file
- Source line
- Function name
- Error message

This information is included in the generated exception.

---

# Converting WT::Code into Exceptions

Applications often prefer exceptions while engine modules return `WT::Code`.

WatchTower provides `WT_CheckWTC` to bridge both approaches.

```cpp
WT_CheckWTC(InitializeRenderer());
```

If initialization fails, an exception containing the complete error chain is thrown automatically.

---

# Catching Exceptions

WatchTower exceptions behave like standard C++ exceptions.

```cpp
try
{
    WT_CheckWTC(InitializeRenderer());
}
catch(const WT::WatchTower::Exception& e)
{
    std::cout << e.what() << std::endl;
}
```

The generated message includes the original error and the chain of functions that led to it.

---

# Your First WatchTower Program

```cpp
#include <WT/WatchTower.hpp>

WT::Code Initialize()
{
    auto& wt = WT::WatchTower::GetInstance();

    wt.Log("Initializing...");

    return WTC_SUCCESS;
}

int main()
{
    auto& wt = WT::WatchTower::GetInstance();

    wt.Init();

    try
    {
        WT_CheckWTC(Initialize());

        wt.Succeed("Application started successfully.");
    }
    catch(const WT::WatchTower::Exception& e)
    {
        std::cout << e.what() << std::endl;
    }

    return 0;
}
```

---

# Next Steps

Now that you have a basic understanding of WatchTower, continue with the following guides:

- **ErrorHandling.md** — Learn about `WT::Code`, exceptions, and error propagation.
- **Graphics.md** — Graphics API helpers for OpenGL, DirectX, and Windows.
- **Reference.md** — Complete API and macro reference.