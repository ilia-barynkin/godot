/**************************************************************************/
/*  egl_manager_offscreen.cpp                                             */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             GODOT ENGINE                               */
/*                        https://godotengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#include "glad/egl.h"
#include "egl_manager_offscreen.h"
#include <platform_gl.h>
constexpr EGLenum platform_gbm = 0x31D7;

#ifndef DBK_GBM_LIBRARY_NAME
#define DBK_GBM_LIBRARY_NAME "libgbm.so"
#endif

#ifndef DBK_GBM_DRM_DEVICE_PATH
#define DBK_GBM_DRM_DEVICE_PATH "/dev/dri/card1"
#endif

EGLManagerOffscreen::EGLManagerOffscreen(const Size2i &p_size) : 
    gctx(DBK_GBM_LIBRARY_NAME, DBK_GBM_DRM_DEVICE_PATH),
    pbuf_w(p_size.x),
    pbuf_h(p_size.y),
    frame(memnew(Image(pbuf_w, pbuf_h, false, Image::FORMAT_RGBA8))) {
};

EGLManagerOffscreen::~EGLManagerOffscreen() {
    if (!eglTerminate(egl_display)) {
        ERR_PRINT(egl_err().data());
    }
};

Error EGLManagerOffscreen::initialize() {
    if (!gladLoaderLoadEGL(EGL_NO_DISPLAY)) {
        ERR_PRINT("gladLoaderLoadEGL first call error");
        return ERR_UNAVAILABLE;
    }

    if (gctx.is_ok)
        egl_display = eglGetPlatformDisplayEXT(platform_gbm, gctx.gbm_dev, nullptr); //- ошибка тут
    else {
        ERR_PRINT("gbm init failed");
        egl_display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    }

    if (egl_display == EGL_NO_DISPLAY) {
        ERR_PRINT(egl_err().data());
        return FAILED;
    }

    const EGLint cfg_attr[] = {
		EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
		EGL_BLUE_SIZE, 8,
		EGL_GREEN_SIZE, 8,
		EGL_RED_SIZE, 8,
		EGL_DEPTH_SIZE, 8,
		EGL_RENDERABLE_TYPE,
		EGL_OPENGL_ES3_BIT,
		EGL_NONE,
	};

    const EGLint pbuffer_attr[] = {
        EGL_WIDTH, pbuf_w,
        EGL_HEIGHT, pbuf_h,
        EGL_NONE
    };

    if (!eglInitialize(egl_display, &egl_ver_major, &egl_ver_minor)) {
        ERR_PRINT(egl_err().data());
        return ERR_UNAVAILABLE;
    };

    if (!gladLoaderLoadEGL(egl_display)) {
        ERR_PRINT("gladLoaderLoadEGL 2nd call error");
        return ERR_UNAVAILABLE;
    }

    EGLint num_cfgs;
    EGLConfig egl_cfg;
    if (!eglChooseConfig(egl_display, cfg_attr, &egl_cfg, 1, &num_cfgs)) {
        ERR_PRINT(egl_err().data());
        return FAILED;
    } else if (num_cfgs == 0) {
        ERR_PRINT("num configs = 0");
        return FAILED;
    }

    egl_surface = eglCreatePbufferSurface(egl_display, egl_cfg, pbuffer_attr);
    if (egl_surface == EGL_NO_SURFACE) {
        ERR_PRINT(egl_err().data());
        return FAILED;
    }

    if (!eglBindAPI(EGL_OPENGL_ES_API)) {
        ERR_PRINT(egl_err().data());
        return FAILED;
    }

    const EGLint context_attrs[] = { EGL_CONTEXT_MAJOR_VERSION, 3, EGL_NONE };

    egl_context = eglCreateContext(egl_display, egl_cfg, EGL_NO_CONTEXT, context_attrs);

    if (egl_context == EGL_NO_CONTEXT) {
        ERR_PRINT(egl_err().data());
        return FAILED;
    }

    return Error::OK;
}

Error EGLManagerOffscreen::make_current() {
    if (!eglMakeCurrent(egl_display, egl_surface, egl_surface, egl_context)) {
        ERR_PRINT(egl_err().data());
        return FAILED;   
    }

    return Error::OK;
}

void EGLManagerOffscreen::release_current() {
    if (!eglMakeCurrent(egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT)) {
        ERR_PRINT(egl_err().data());
    }
}

Ref<Image> EGLManagerOffscreen::read_frame() const {
    glReadPixels(0, 0, pbuf_w, pbuf_h, GL_RGBA, GL_UNSIGNED_BYTE, frame->ptrw());
    frame->flip_y();
    return frame;
}