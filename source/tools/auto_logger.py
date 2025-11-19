Import("env")
import subprocess
import os

# Start serial_logger.py after Upload
def after_upload(source, target, env):
    subprocess.Popen(["python3", "tools/serial_logger.py"])

env.AddPostAction("upload", after_upload)