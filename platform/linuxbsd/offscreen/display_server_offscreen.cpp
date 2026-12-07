/**************************************************************************/
/*  display_server_offscreen.cpp                                          */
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

#include "display_server_offscreen.h"
#include "core/error/error_macros.h"
#include "drivers/gles3/rasterizer_gles3.h"
#include "servers/display/display_server.h"
#include "servers/display/display_server_enums.h"

DisplayServer* DisplayServerOffscreen::create_func(const String &p_rendering_driver, DisplayServerEnums::WindowMode p_mode, DisplayServerEnums::VSyncMode p_vsync_mode, uint32_t p_flags, const Point2i *p_position, const Size2i &p_resolution, int p_screen, DisplayServerEnums::Context p_context, int64_t p_parent_window, Error &r_error) {
    auto *ds = memnew(DisplayServerOffscreen(p_resolution, r_error));

    r_error = ds->egl_manager_offscreen.initialize();
    if (r_error != OK) {
        ERR_PRINT("Can't init egl offscreen");
        memdelete(ds);
        return nullptr;
    }

    r_error = ds->egl_manager_offscreen.make_current();
    
    if (r_error != OK) {
        ERR_PRINT("Can't egl make current");
        memdelete(ds);
        return nullptr;
    }

    RasterizerGLES3::make_current(false);

    r_error = OK;

    return ds;
}

Vector<String> DisplayServerOffscreen::get_rendering_drivers_func() {
    Vector<String> drivers;

    #ifdef GLES3_ENABLED
        drivers.push_back("opengl3_es");
    #else
        ERR_PRINT("GLES3 disabled");
    #endif

    return drivers;
}

void DisplayServerOffscreen::register_offscreen_driver() {
    register_create_function("egl_offscreen", create_func, get_rendering_drivers_func);
}

DisplayServerOffscreen::DisplayServerOffscreen(const Size2i &p_resolution, Error &r_error) :
    resolution(p_resolution),
    egl_manager_offscreen(resolution) {
        size = resolution;
    }

String DisplayServerOffscreen::get_name() const {
    return "egl_offscreen";
}

bool DisplayServerOffscreen::has_feature(DisplayServerEnums::Feature p_feature) const {
    return false; // odot
}

int DisplayServerOffscreen::get_screen_count() const {
    return 1;
}

Size2i DisplayServerOffscreen::screen_get_size(int p_screen) const {
    if (p_screen == DisplayServerEnums::SCREEN_OF_MAIN_WINDOW) {
        return resolution;
    }
    else {
        ERR_PRINT("wrong screen");
        return Size2i{};
    }
};

Rect2i DisplayServerOffscreen::screen_get_usable_rect(int p_screen) const {
    ERR_FAIL_COND_V(p_screen == DisplayServerEnums::SCREEN_OF_MAIN_WINDOW, Rect2i{});
    
    return Rect2i {{0,0}, resolution};
}

Vector<DisplayServerEnums::WindowID> DisplayServerOffscreen::get_window_list() const {
    return {DisplayServerEnums::MAIN_WINDOW_ID};
}

int DisplayServerOffscreen::window_get_current_screen(DisplayServerEnums::WindowID p_window) const {
    ERR_FAIL_COND_V(p_window != DisplayServerEnums::MAIN_WINDOW_ID, 0);
    return DisplayServerEnums::SCREEN_OF_MAIN_WINDOW;
}

void DisplayServerOffscreen::window_set_size(const Size2i p_size, DisplayServerEnums::WindowID p_window) {
    ERR_FAIL_COND(p_window != DisplayServerEnums::MAIN_WINDOW_ID);
    resolution = p_size;
};

DisplayServerEnums::WindowMode DisplayServerOffscreen::window_get_mode(DisplayServerEnums::WindowID p_window) const {
    ERR_FAIL_COND_V(p_window != DisplayServerEnums::MAIN_WINDOW_ID, DisplayServerEnums::WindowMode::WINDOW_MODE_MINIMIZED);
    return DisplayServerEnums::WINDOW_MODE_WINDOWED;

};

DisplayServerEnums::VSyncMode DisplayServerOffscreen::window_get_vsync_mode(DisplayServerEnums::WindowID p_window) const {
    ERR_FAIL_COND_V(p_window != DisplayServerEnums::MAIN_WINDOW_ID, DisplayServerEnums::VSYNC_DISABLED);
    return DisplayServerEnums::VSYNC_DISABLED; // odot
};

bool DisplayServerOffscreen::window_can_draw(DisplayServerEnums::WindowID p_window) const {
    if (p_window == DisplayServerEnums::MAIN_WINDOW_ID)
        return true; // odot

    return false;
}

bool DisplayServerOffscreen::can_any_window_draw() const {
    return window_can_draw(DisplayServerEnums::MAIN_WINDOW_ID);
}

void DisplayServerOffscreen::gl_window_make_current(DisplayServerEnums::WindowID p_window_id) {
    ERR_FAIL_COND(p_window_id != DisplayServerEnums::MAIN_WINDOW_ID);
    egl_manager_offscreen.make_current();
}

void DisplayServerOffscreen::release_rendering_thread() {
    egl_manager_offscreen.release_current();
}

// Publish the completed frame from the render thread.
void DisplayServerOffscreen::swap_buffers() {
    last_frame = egl_manager_offscreen.read_frame();
    return;
}
// A CPU snapshot, or a null reference until the first frame is available.
Ref<Image> DisplayServerOffscreen::screen_get_image(int p_screen) const {
    if (_get_screen_index(p_screen) == 0) {
        return last_frame;
    }
    return {};
}