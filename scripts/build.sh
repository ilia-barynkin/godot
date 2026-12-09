#!/usr/bin/env bash

set -euo pipefail
project_dir=$(cd -- "$(dirname -- "$0")/.." && pwd -P)
cd -- "$project_dir"
CC="gcc"
CXX="g++"

CONFIG=${1:-}
if [[ "$CONFIG" != debug && "$CONFIG" != release ]]; then
    echo "Usage: ${0##*/} debug|release" >&2
    exit 1
fi

# godot scons build options

# target config

g_target="editor"
g_platform="linuxbsd"
g_arch="x86_64"

if [[ "$CONFIG" == "debug" ]]; then
    g_dev_build="yes"
    g_debug_symbols="yes"
    g_production="no"
    g_lto="none"
else
    g_dev_build="no"
    g_debug_symbols="no"
    g_production="yes"
    g_lto="full"
fi

# options
g_use_static_cpp="no"
g_precision="double"
g_dev_mode=$g_dev_build
g_profiler_record_on_demand="no"
g_compiledb="yes"
g_num_jobs="${CMAKE_BUILD_PARALLEL_LEVEL:-$(nproc)}"
g_werror="no"
g_use_precise_math_checks="yes"
g_strict_checks="yes"
g_engine_update_check="no"
g_sdl="no"
g_vulkan="no"
g_opengl3="yes"
g_use_volk="no"
g_angle="no"
g_wayland="yes"
g_x11="no"
g_alsa="no"
g_pulseaudio="no"
g_dbus="no"
g_speechd="no"
g_accesskit="no"
g_rendering_device="no"
g_forward_plus_renderer="no"
g_forward_mobile_renderer="no"
g_tests="no"
g_deprecated="no"

# modules

#unneded
g_module_bmp_enabled="no"
g_module_camera_enabled="no"
g_module_enet_enabled="no"
g_module_godot_physics_2d_enabled="no"
g_module_godot_physics_3d_enabled="no"
g_module_gridmap_enabled="no"
g_module_hdr_enabled="no"
g_module_interactive_music_enabled="no"
g_module_jolt_physics_enabled="no"
g_module_jsonrpc_enabled="no"
g_module_lightmapper_rd_enabled="no"
g_module_mobile_vr_enabled="no"
g_module_mono_enabled="no"
g_module_mp3_enabled="no"
g_module_multiplayer_enabled="no"
g_module_navigation_2d_enabled="no"
g_module_navigation_3d_enabled="no"
g_module_noise_enabled="no"
g_module_ogg_enabled="no"
g_module_openxr_enabled="no"
g_module_raycast_enabled="no"
g_module_theora_enabled="no"
g_module_tinyexr_enabled="yes"
g_module_upnp_enabled="no"
g_module_vhacd_enabled="no"
g_module_visionos_xr_enabled="no"
g_module_visual_shader_enabled="no"
g_module_vorbis_enabled="no"
g_module_webxr_enabled="no"
g_module_xatlas_unwrap_enabled="no"

# defaults that should be left well alone
#g_module_astcenc_enabled="no"
#g_module_basis_universal_enabled="no"
#g_module_bcdec_enabled="no"
#g_module_betsy_enabled="no"
#g_module_csg_enabled="no"
#g_module_cvtt_enabled="no"
#g_module_dds_enabled="no"
#g_module_etcpak_enabled="no"
#g_module_fbx_enabled="no"
#g_module_freetype_enabled="no"
#g_module_gdscript_enabled="no"
#g_module_glslang_enabled="no"
#g_module_gltf_enabled="no"
#g_module_jpg_enabled="no"
#g_module_ktx_enabled="no"
#g_module_mbedtls_enabled="no"
#g_module_meshoptimizer_enabled="no"
#g_module_msdfgen_enabled="no"
#g_module_objectdb_profiler_enabled="no"
#g_module_svg_enabled="no"
#g_module_text_server_adv_enabled="no"
#g_module_text_server_fb_enabled="no"
#g_module_texture_streaming_enabled="no"
#g_module_tga_enabled="no"
#g_module_tilemap_enabled="no"
#g_module_webp_enabled="no"
#g_module_webrtc_enabled="no"
#g_module_websocket_enabled="no"
#g_module_zip_enabled="no"
scons -c

scons \
    "CXX=$CXX" \
    "CC=$CC" \
    "platform=$g_platform" \
    "arch=$g_arch" \
    "target=$g_target" \
    "dev_build=$g_dev_build" \
    "debug_symbols=$g_debug_symbols" \
    "production=$g_production" \
    "lto=$g_lto" \
    "use_static_cpp=$g_use_static_cpp" \
    "precision=$g_precision" \
    "dev_mode=$g_dev_mode" \
    "profiler_record_on_demand=$g_profiler_record_on_demand" \
    "compiledb=$g_compiledb" \
    "num_jobs=$g_num_jobs" \
    "werror=$g_werror" \
    "use_precise_math_checks=$g_use_precise_math_checks" \
    "strict_checks=$g_strict_checks" \
    "engine_update_check=$g_engine_update_check" \
    "sdl=$g_sdl" \
    "vulkan=$g_vulkan" \
    "opengl3=$g_opengl3" \
    "use_volk=$g_use_volk" \
    "angle=$g_angle" \
    "wayland=$g_wayland" \
    "x11=$g_x11" \
    "alsa=$g_alsa" \
    "pulseaudio=$g_pulseaudio" \
    "dbus=$g_dbus" \
    "speechd=$g_speechd" \
    "accesskit=$g_accesskit" \
    "rendering_device=$g_rendering_device" \
    "forward_plus_renderer=$g_forward_plus_renderer" \
    "forward_mobile_renderer=$g_forward_mobile_renderer" \
    "tests=$g_tests" \
    "deprecated=$g_deprecated" \
    "module_bmp_enabled=$g_module_bmp_enabled" \
    "module_camera_enabled=$g_module_camera_enabled" \
    "module_enet_enabled=$g_module_enet_enabled" \
    "module_godot_physics_2d_enabled=$g_module_godot_physics_2d_enabled" \
    "module_godot_physics_3d_enabled=$g_module_godot_physics_3d_enabled" \
    "module_gridmap_enabled=$g_module_gridmap_enabled" \
    "module_hdr_enabled=$g_module_hdr_enabled" \
    "module_interactive_music_enabled=$g_module_interactive_music_enabled" \
    "module_jolt_physics_enabled=$g_module_jolt_physics_enabled" \
    "module_jsonrpc_enabled=$g_module_jsonrpc_enabled" \
    "module_lightmapper_rd_enabled=$g_module_lightmapper_rd_enabled" \
    "module_mobile_vr_enabled=$g_module_mobile_vr_enabled" \
    "module_mono_enabled=$g_module_mono_enabled" \
    "module_mp3_enabled=$g_module_mp3_enabled" \
    "module_multiplayer_enabled=$g_module_multiplayer_enabled" \
    "module_navigation_2d_enabled=$g_module_navigation_2d_enabled" \
    "module_navigation_3d_enabled=$g_module_navigation_3d_enabled" \
    "module_noise_enabled=$g_module_noise_enabled" \
    "module_ogg_enabled=$g_module_ogg_enabled" \
    "module_openxr_enabled=$g_module_openxr_enabled" \
    "module_raycast_enabled=$g_module_raycast_enabled" \
    "module_theora_enabled=$g_module_theora_enabled" \
    "module_tinyexr_enabled=$g_module_tinyexr_enabled" \
    "module_upnp_enabled=$g_module_upnp_enabled" \
    "module_vhacd_enabled=$g_module_vhacd_enabled" \
    "module_visionos_xr_enabled=$g_module_visionos_xr_enabled" \
    "module_visual_shader_enabled=$g_module_visual_shader_enabled" \
    "module_vorbis_enabled=$g_module_vorbis_enabled" \
    "module_webxr_enabled=$g_module_webxr_enabled" \
    "module_xatlas_unwrap_enabled=$g_module_xatlas_unwrap_enabled"

output_dir="$project_dir/build/$g_arch/$CONFIG"
mkdir -p -- "$output_dir"

editor="godot.$g_platform.$g_target"
if [[ "$g_dev_build" == yes ]]; then editor+=.dev; fi
if [[ "$g_precision" == double ]]; then editor+=.double; fi
editor+=".$g_arch"
cp -a -- "bin/$editor" "$output_dir/godot-editor"

# Keep the timestamp of an unchanged API so Ninja can reuse the C++ bindings.
api_dir=$(mktemp -d -- "$output_dir/api.XXXXXX")
trap 'rm -rf -- "$api_dir"' EXIT
cd -- "$api_dir"
"$output_dir/godot-editor" --headless --dump-extension-api
test -s extension_api.json
if ! cmp -s extension_api.json "$output_dir/extension_api.json"; then
    mv -- extension_api.json "$output_dir/"
fi
