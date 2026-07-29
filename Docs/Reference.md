# API Reference

This document contains a complete reference for the public API provided by WatchTower.

---

# Contents

- WT::Code
- WatchTower
- Exception
- Error Propagation
- Logging
- Windows Helpers
- OpenGL Helpers
- DirectX Helpers

---

# WT::Code

Represents the result of an operation.

```cpp
struct Code
```

A `WT::Code` object contains:

| Member | Description |
|---------|-------------|
| `failed` | Indicates whether the operation failed. |
| `function` | Name of the function that created the result. |
| `content` | Human-readable error message. |
| `child` | Nested error used for propagation. |

---

## Member Functions

### ok()

```cpp
bool ok() const;
```

Returns `true` if the operation succeeded.

Example:

```cpp
if(result.ok())
{
    ...
}
```

---

### operator bool()

```cpp
operator bool() const;
```

Allows a `WT::Code` object to be used directly in conditions.

```cpp
if(result)
{
    ...
}
```

---

## Static Functions

### Succeed()

```cpp
WT::Code::Succeed(...)
```

Creates a successful result.

Normally accessed through

```cpp
WTC_SUCCESS
```

---

### Fail()

```cpp
WT::Code::Fail(...)
```

Creates a failed result.

Normally accessed through

```cpp
WTC_FAIL(...)
```

---

# WatchTower

Singleton responsible for logging and diagnostics.

Retrieve the global instance using

```cpp
auto& wt = WT::WatchTower::GetInstance();
```

---

## Init()

```cpp
void Init();
```

Initializes WatchTower.

---

## Log()

```cpp
void Log(std::string message);
```

Writes a normal log message.

Example

```cpp
wt.Log("Loading assets...");
```

---

## Warn()

```cpp
void Warn(std::string message);
```

Writes a warning.

Example

```cpp
wt.Warn("Texture format is deprecated.");
```

---

## Error()

```cpp
void Error(std::string message);
```

Writes an error message.

Example

```cpp
wt.Error("Unable to create renderer.");
```

---

## Succeed()

```cpp
void Succeed(std::string message);
```

Writes a success message.

Example

```cpp
wt.Succeed("Initialization completed.");
```

---

# Exception

```cpp
WT::WatchTower::Exception
```

Represents an unrecoverable error.

Exceptions automatically include:

- Source file
- Source line
- Function name
- Error description

Retrieve the message using

```cpp
e.what()
```

---

# Error Propagation Macros

---

## WTC_SUCCESS

```cpp
return WTC_SUCCESS;
```

Returns a successful `WT::Code`.

---

## WTC_FAIL

```cpp
return WTC_FAIL("message");
```

Returns a failed result.

---

## WTC_FAIL_MSG

Same as `WTC_FAIL`.

```cpp
return WTC_FAIL_MSG("message");
```

---

## WTC_FAIL_CHILD

Wraps another `WT::Code` as a child.

Normally this macro is not used directly.

---

## WTC_PASS

```cpp
WTC_PASS(Function());
```

Propagates failures automatically.

Equivalent to

```cpp
auto code = Function();

if(code.failed)
    return WTC_FAIL_CHILD(std::move(code));
```

---

## WTC_TRY

Alias of `WTC_PASS`.

---

# Exception Macros

---

## WT_Error

```cpp
WT_Error("Something failed");
```

Throws a `WT::WatchTower::Exception`.

---

## WT_Error_Message

```cpp
WT_Error_Message("message");
```

Throws an exception without file and line information.

---

## WT_SDLError

```cpp
WT_SDLError();
```

Throws an exception using the current SDL error.

---

## WT_CheckWTC

```cpp
WT_CheckWTC(Function());
```

Converts a failed `WT::Code` into an exception.

This is typically used at the application's top level.

---

# Windows Helpers

Available only on Windows.

---

## WT_CheckHR

```cpp
WT_CheckHR(hr);
```

Throws if `FAILED(hr)`.

---

## WT_CheckJHR

Throws an exception directly from an HRESULT.

---

## WT_CheckLHR

Checks the result of `GetLastError()`.

---

## WTC_CheckHR

Returns a failed `WT::Code` instead of throwing.

Useful inside engine code.

---

# OpenGL Helpers

Available when `_GL` is enabled.

---

## WT_CheckGL

```cpp
WT_CheckGL(error);
```

Throws if the supplied OpenGL error code is not `GL_NO_ERROR`.

---

## WT_CheckLGL

```cpp
WT_CheckLGL();
```

Checks the result of `glGetError()`.

---

## WT_CheckLGL_Log

Logs the current OpenGL error without throwing.

---

## WT_CheckJGL

Throws directly from an OpenGL error code.

---

## WTC_CheckGL

Returns a failed `WT::Code`.

---

## WTC_CheckLGL

Equivalent to

```cpp
WTC_CheckGL(glGetError());
```

---

# DirectX Helpers

Available when `_DX` is enabled.

---

## GFX_Check

Throws if an HRESULT indicates failure.

---

## GFX_CheckAll

Throws using both the HRESULT and the DirectX debug layer information.

---

## GFX_CheckBD

Checks only the DirectX debug layer.

---

## GFX_CheckInfo

Shortcut for checking the current device.

---

## GFXWTC_Check

Returns a failed `WT::Code` instead of throwing.

---

## GFXWTC_CheckAll

Returns a failed `WT::Code` using DirectX debug layer information.

---

## GFXWTC_CheckBD

Returns debug-layer messages as a `WT::Code`.

---

## GFXWTC_CheckInfo

Shortcut for checking the current DirectX device.

---

# Compatibility Macros

WatchTower also provides compatibility aliases for older code.

```cpp
WT_SUCCESS
```

Equivalent to

```cpp
WTC_SUCCESS
```

---

# Summary

WatchTower provides two complementary APIs:

- `WT::Code` for recoverable errors.
- `WT::WatchTower::Exception` for unrecoverable failures.

In general, engine modules should return `WT::Code`, while applications convert failures into exceptions using `WT_CheckWTC`.