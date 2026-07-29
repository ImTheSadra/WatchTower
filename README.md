# WatchTower

> A lightweight diagnostics, logging and error management library for **Pengine**.

![WatchTower](./logo.png)

WatchTower is the central diagnostics system used by Pengine. It provides a consistent interface for logging, exception handling, recoverable error propagation, and graphics API validation.

Unlike traditional logging libraries, WatchTower keeps the entire error chain alive. When a function fails, every caller in the chain is preserved, making debugging significantly easier.

---

## Features

- Lightweight C++ library
- Console logging
- Recoverable errors (`WT::Code`)
- Exception-based error handling
- Automatic function tracking
- Nested error propagation
- Windows `HRESULT` support
- OpenGL error translation
- DirectX debug layer integration
- Simple helper macros

---

## Quick Example

```cpp
WT::Code Renderer::Initialize()
{
    WTC_PASS(CreateDevice());
    WTC_PASS(CreateSwapchain());
    WTC_PASS(CreateShaders());

    return WTC_SUCCESS;
}

try
{
    WT_CheckWTC(Renderer::Initialize());
}
catch(const WT::WatchTower::Exception& e)
{
    std::cout << e.what() << std::endl;
}
```

---

## Documentation

| File | Description |
|------|-------------|
| [**Docs/GettingStarted.md**]("./Docs/GettingStarted.md")  | Installation and first steps |
| [**Docs/ErrorHandling.md**]("./Docs/ErrorHandling.md")    | WT::Code, Exceptions and Error Chains |
| [**Docs/Graphics.md**]("./Docs/Graphics.md")              | OpenGL, DirectX and Windows helpers |
| [**Docs/Reference.md**]("./Docs/Reference.md")            | Complete API and macro reference |

---

## Design Goals

WatchTower was designed around four principles:

- **Readable diagnostics** - Error messages should be easy to understand.
- **Minimal boilerplate** - Common operations should require only one line.
- **Portable** - Platform-specific helpers are optional.
- **Preserve context** - Errors should never lose where they originated.