#!/usr/bin/env python
from SCons.Script import Default, Glob
import os

# 1. Delegate toolchain and platform setup (including Android NDK) to godot-cpp
env = SConscript("godot-cpp/SConstruct")

if env["platform"] == "android":
    env.Append(CXXFLAGS=["-fexceptions"])
    if env["target"] == "template_release":
        env.Append(
            CCFLAGS=["-O3", "-fvisibility=hidden", "-ffunction-sections", "-fdata-sections"],
            LINKFLAGS=["-Wl,--gc-sections", "-Wl,--strip-all"],
        )
elif env["platform"] == "windows" and env["target"] == "template_release":
    if env.get("CC") and "mingw" in str(env.get("CC")).lower():
        env.Append(CCFLAGS=["-O3", "-fvisibility=hidden"])
        env.Append(LINKFLAGS=["-Wl,--strip-all"])
    else:
        env.Append(CXXFLAGS=["/O2", "/GL"])
        env.Append(LINKFLAGS=["/LTCG"])

# 2. Add include paths and preprocessor defines for your extension and etcpak
env.Append(CPPPATH=[
    "src",
    ".",
    "thirdparty/etcpak",
    "thirdparty/etcpak/bcdec",
])

env.Append(CPPDEFINES=[
    "ETCPAK_NO_PNG",
])

# 3. Gather extension and etcpak source files (exclude standalone main.cpp and unused helpers)
excluded_etcpak = {
    "main.cpp",
    "Application.cpp",
    "BitmapDownsampled.cpp",
    "DataProvider.cpp",
}

etcpak_sources = [
    f for f in Glob("thirdparty/etcpak/*.cpp")
    if os.path.basename(str(f)) not in excluded_etcpak
]

bcdec_c = list(Glob("thirdparty/etcpak/*.c")) + list(Glob("thirdparty/etcpak/bcdec/*.c"))

src_files = list(Glob("src/*.cpp")) + etcpak_sources + bcdec_c

# 4. Resolve output library path dynamically
suffix = env["SHLIBSUFFIX"]
target_name = f"libetcpak_gd.{env['platform']}.{env['target']}.{env['arch']}{suffix}"
library_target = os.path.join("project", "addons", "etcpak", "bin", target_name)

# 5. Compile shared library using godot-cpp's configured environment
library = env.SharedLibrary(target=library_target, source=src_files)
Default(library)