# Error Handling

One of the primary goals of WatchTower is to make error handling simple while preserving as much debugging information as possible.

WatchTower supports two complementary approaches:

- **Recoverable errors**, represented by `WT::Code`.
- **Unrecoverable errors**, represented by `WT::WatchTower::Exception`.

The recommended approach is to use `WT::Code` inside libraries and engine modules, then convert it into an exception only at the application's boundary.

---

# WT::Code

`WT::Code` is a lightweight object that represents the result of an operation.

Unlike a simple `bool`, it contains additional information about a failure:

- Whether the operation failed.
- The function where the failure occurred.
- A human-readable error message.
- A child error that preserves the previous failure.

This allows errors to travel through multiple layers without losing context.

---

## Returning Success

Successful operations should return `WTC_SUCCESS`.

```cpp
WT::Code LoadTexture(...)
{
    ...

    return WTC_SUCCESS;
}
```

This is equivalent to:

```cpp
return WT::Code::Succeed(__FUNCTION__);
```

---

## Returning a Failure

If an operation cannot continue, return a failure with a descriptive message.

```cpp
WT::Code LoadTexture(...)
{
    if (!fileExists)
        return WTC_FAIL("Texture file not found");
}
```

Choose messages that explain **what happened**, not **what the caller should do**.

Good:

```text
Texture file not found
```

Bad:

```text
Error 12
```

---

# Error Propagation

Most engine functions simply call other functions.

Instead of manually checking every return value, use `WTC_PASS`.

```cpp
WT::Code CreateRenderer()
{
    WTC_PASS(CreateDevice());
    WTC_PASS(CreateSwapchain());
    WTC_PASS(CreateShaders());

    return WTC_SUCCESS;
}
```

If one of the called functions fails, the error is automatically returned to the caller while preserving the entire chain.

Without `WTC_PASS`, the same code would look like:

```cpp
auto result = CreateDevice();

if(result.failed)
    return WTC_FAIL_CHILD(std::move(result));
```

Using `WTC_PASS` keeps code clean and consistent.

---

# Error Chains

One of WatchTower's defining features is nested error propagation.

Suppose the following call sequence:

```text
InitializeEngine()
    └── CreateRenderer()
            └── CreateShaders()
                    └── CompileVertexShader()
```

If shader compilation fails:

```cpp
return WTC_FAIL("Vertex shader compilation failed");
```

The final error still contains the complete path:

```text
InitializeEngine
    ↓
CreateRenderer
    ↓
CreateShaders
    ↓
CompileVertexShader

Vertex shader compilation failed
```

Instead of only seeing the last error, you immediately know how execution reached it.

---

# Exceptions

For unrecoverable failures, WatchTower provides `WT::WatchTower::Exception`.

Exceptions automatically include debugging information such as:

- Source file
- Source line
- Function name
- Error description

Example:

```cpp
WT_Error("Renderer initialization failed");
```

Internally, this throws:

```cpp
throw WT::WatchTower::Exception(
    __FILE__,
    __LINE__,
    "Renderer initialization failed",
    __FUNCTION__
);
```

---

# Converting WT::Code into Exceptions

Applications often prefer exceptions while engine modules return `WT::Code`.

`WT_CheckWTC` bridges these two systems.

```cpp
WT_CheckWTC(InitializeRenderer());
```

If the returned value represents a failure, WatchTower automatically throws an exception containing the full error chain.

This keeps engine code exception-free while still allowing applications to use `try` / `catch`.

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

The generated message includes both the original failure and the chain of functions that led to it.

---

# Choosing Between WT::Code and Exceptions

As a general guideline:

Use `WT::Code` when:

- Writing engine code.
- Writing reusable libraries.
- The caller can recover from the error.
- The failure is part of normal execution.

Use exceptions when:

- Recovery is impossible.
- The application should terminate or change execution flow.
- The error reaches the application's boundary.

In most cases, engine modules should return `WT::Code`, while the application converts failures into exceptions using `WT_CheckWTC`.