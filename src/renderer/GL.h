#pragma once

// Glew on desktop, WebGL2 (GLES 3.0) in the browser
#ifdef __EMSCRIPTEN__
#include <GLES3/gl3.h>
#else
#include <GL/glew.h>
#endif
