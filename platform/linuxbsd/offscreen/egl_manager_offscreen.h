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

#if defined(EGL_ENABLED) && defined(GLES3_ENABLED)

#include "core/io/image.h"

#include <platform_egl.h>

// Owns one OpenGL ES 3 context and its pbuffer for the lifetime of the server.
class EGLManagerOffscreen {
	EGLDisplay display = EGL_NO_DISPLAY;
	EGLContext context = EGL_NO_CONTEXT;
	EGLSurface surface = EGL_NO_SURFACE;

public:
	EGLManagerOffscreen();
	~EGLManagerOffscreen();
	EGLManagerOffscreen(const EGLManagerOffscreen &) = delete;
	EGLManagerOffscreen &operator=(const EGLManagerOffscreen &) = delete;

	// On success the pbuffer has p_size pixels and the context is current on this thread.
	Error initialize(const Size2i &p_size);
	Error make_current();
	void release_current();

	// Requires the context on the calling thread. Returns a top-down RGBA8 image.
	Ref<Image> read_frame() const;
};

#endif // EGL_ENABLED && GLES3_ENABLED
