# OpenGL in VS Code

This workspace is configured for the MSYS2 UCRT64 GCC toolchain at
`C:\msys64\ucrt64`.

## Dependencies

In an MSYS2 UCRT64 terminal, install GLFW:

```sh
pacman -S mingw-w64-ucrt-x86_64-glfw
```

The generated GLAD files should be in the workspace as follows:

```text
include/glad/glad.h
include/KHR/khrplatform.h
src/glad.c
```

`opengl.c` uses the GLAD `gladLoadGLLoader` API.

## Build and debug

Open `opengl.c` and press **Ctrl+Shift+B** to build. Press **F5** to build and
launch the program under GDB. The GLFW DLL directory is added to `PATH` by the
debug configuration.
