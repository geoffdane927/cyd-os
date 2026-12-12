# Add GCC's LTO plugin explicitly for pioarduino's ESP32 4.0 framework.
# Some PlatformIO link invocations reach ld without auto-discovering the plugin,
# which makes every slim-LTO framework/library object fail at link time.
Import("env")
import os
import shlex
import subprocess

cc = env.subst("$CC")
try:
    command = shlex.split(cc)
    plugin = subprocess.check_output(
        command + ["-print-file-name=liblto_plugin.so"],
        text=True
    ).strip()
    if plugin and os.path.isfile(plugin):
        env.Append(LINKFLAGS=["-Wl,-plugin," + plugin])
        print("CYD-OS: enabled GCC LTO linker plugin: " + plugin)
    else:
        print("CYD-OS WARNING: GCC LTO plugin was not found: " + plugin)
except Exception as exc:
    print("CYD-OS WARNING: could not configure LTO linker plugin: " + str(exc))
