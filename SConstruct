import os
from SCons.Script import ARGUMENTS, DefaultEnvironment, Environment, Glob

opts_platform = ARGUMENTS.get("platform", DefaultEnvironment().get("PLATFORM", "windows"))
opts_target = ARGUMENTS.get("target", "template_debug")
opts_arch = ARGUMENTS.get("arch", "x86_64")
api_level = ARGUMENTS.get("android_api_level", "24")

if opts_platform == "android":
    ndk_root = os.environ.get("ANDROID_NDK_ROOT") or os.environ.get("ANDROID_NDK_HOME")
    if not ndk_root:
        raise RuntimeError("ANDROID_NDK_ROOT is not set for platform=android.")

    llvm_bin = os.path.join(ndk_root, "toolchains", "llvm", "prebuilt", "linux-x86_64", "bin")
    triple = f"aarch64-linux-android{api_level}"

    env = Environment(
        tools=["clang", "clangxx", "ar", "link"],
        ENV={"PATH": llvm_bin + os.pathsep + os.environ.get("PATH", "")},
    )
    env.Replace(
        CC=os.path.join(llvm_bin, f"{triple}-clang"),
        CXX=os.path.join(llvm_bin, f"{triple}-clang++"),
        AR=os.path.join(llvm_bin, "llvm-ar"),
        RANLIB=os.path.join(llvm_bin, "llvm-ranlib"),
    )
    env.Append(
        CCFLAGS=["-fPIC", "-fno-strict-aliasing"],
        LINKFLAGS=["-shared", "-Wl,-z,max-page-size=16384"],
    )
else:
    env = Environment()

env.Append(CPPPATH=[
    "src",
    "thirdparty/etcpak",
    "godot-cpp/include",
    "godot-cpp/gen/include",
])

sources = [
    s for s in (Glob("src/*.cpp") + Glob("thirdparty/etcpak/*.cpp"))
    if os.path.basename(str(s)) != "main.cpp"
]

if opts_target == "template_release":
    if opts_platform == "android":
        env.Append(
            CCFLAGS=["-O3", "-fvisibility=hidden", "-ffunction-sections", "-fdata-sections"],
            LINKFLAGS=["-Wl,--gc-sections", "-Wl,--strip-all"],
        )
    elif opts_platform == "windows":
        if env.get("CC") and "mingw" in str(env.get("CC")).lower():
            env.Append(CCFLAGS=["-O3", "-fvisibility=hidden"])
            env.Append(LINKFLAGS=["-Wl,--strip-all"])
        else:
            env.Append(CXXFLAGS=["/O2", "/GL"])
            env.Append(LINKFLAGS=["/LTCG"])

# Link prebuilt godot-cpp archive for the active target/arch
# (Adjust suffix if your godot-cpp build names archives with api_level or custom suffix)
cpp_lib = env.File(f"godot-cpp/bin/libgodot-cpp.{opts_platform}.{opts_target}.{opts_arch}.a")
env.Append(LIBS=[cpp_lib])

out_dir = "project/addons/etcpak/bin"
os.makedirs(out_dir, exist_ok=True)

if opts_platform == "windows":
    out_file = f"{out_dir}/libetcpak.windows.{opts_target}.{opts_arch}.dll"
    lib = env.SharedLibrary(target=out_file, source=sources)
elif opts_platform == "android":
    out_file = f"{out_dir}/libetcpak.android.{opts_target}.{opts_arch}.so"
    lib = env.SharedLibrary(target=out_file, source=sources)
else:
    raise ValueError(f"Unsupported platform: {opts_platform}")

Default(lib)