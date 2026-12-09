/**************************************************************************/
/*  egl_manager_offscreen.h                                               */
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

#pragma once

#include "glad/egl.h"
#include <string>
#include <string_view>
#if defined(EGL_ENABLED) && defined(GLES3_ENABLED)

#include "core/io/image.h"
#include <platform_egl.h>
#include "gbm_ctx.h"


// Owns one OpenGL ES 3 context and its pbuffer for the lifetime of the server.
class EGLManagerOffscreen {
	gbm_ctx gctx;
	EGLDisplay egl_display = EGL_NO_DISPLAY;
	EGLContext egl_context = EGL_NO_CONTEXT;
	EGLSurface egl_surface = EGL_NO_SURFACE;

	EGLint pbuf_w;
	EGLint pbuf_h;
	Ref<Image> frame;

	EGLint egl_ver_major {-1}; 
	EGLint egl_ver_minor {-1};
	EGLint last_err{EGL_SUCCESS};

	inline std::string_view egl_err(EGLint err = -1) {
		static std::string errstr(64, '\0');
		if (err == -1) {
			last_err = eglGetError();
		}

		switch (err) {
			//case EGL_SUCCESS: errstr = "EGL_SUCCESS";
			case EGL_NOT_INITIALIZED: errstr = "EGL_NOT_INITIALIZED";
			case EGL_BAD_ACCESS: errstr = "EGL_BAD_ACCESS";
			case EGL_BAD_ALLOC: errstr = "EGL_BAD_ALLOC";
			case EGL_BAD_ATTRIBUTE: errstr = "EGL_BAD_ATTRIBUTE";
			case EGL_BAD_CONTEXT: errstr = "EGL_BAD_CONTEXT";
			case EGL_BAD_CONFIG: errstr = "EGL_BAD_CONFIG";
			case EGL_BAD_CURRENT_SURFACE: errstr = "EGL_BAD_CURRENT_SURFACE";
			case EGL_BAD_DISPLAY: errstr = "EGL_BAD_DISPLAY";
			case EGL_BAD_SURFACE: errstr = "EGL_BAD_SURFACE";
			case EGL_BAD_MATCH: errstr = "EGL_BAD_MATCH";
			case EGL_BAD_PARAMETER: errstr = "EGL_BAD_PARAMETER";
			case EGL_BAD_NATIVE_PIXMAP: errstr = "EGL_BAD_NATIVE_PIXMAP";
			case EGL_BAD_NATIVE_WINDOW: errstr = "EGL_BAD_NATIVE_WINDOW";
			case EGL_CONTEXT_LOST: errstr = "EGL_CONTEXT_LOST";
		}

		return std::string_view(errstr);
	}
	
	public:
	EGLManagerOffscreen(const Size2i &p_size);
	~EGLManagerOffscreen();
	EGLManagerOffscreen(const EGLManagerOffscreen &) = delete;
	EGLManagerOffscreen &operator=(const EGLManagerOffscreen &) = delete;
	
	
	// On success the pbuffer has p_size pixels and the context is current on this thread.
	Error initialize();
	Error make_current();
	void release_current();
	
	// Requires the context on the calling thread. Returns a top-down RGBA8 image.
	Ref<Image> read_frame() const;

	inline EGLint get_last_err() {
		return last_err;
	}
};

#endif // EGL_ENABLED && GLES3_ENABLED
