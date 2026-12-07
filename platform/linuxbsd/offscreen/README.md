# EGL offscreen display driver

Experimental Linux display driver for Godot. It renders to an EGL pbuffer using OpenGL ES 3. After a frame is drawn, `DisplayServer.screen_get_image(0)` returns it as an `Image`.

```sh
godot --display-driver egl_offscreen --rendering-driver opengl3_es
```
