#!/bin/bash
set -e

echo "Installing RP2040 toolchain..."

sudo apt update
sudo apt install -y cmake gcc-arm-none-eabi libnewlib-arm-none-eabi \
    libstdc++-arm-none-eabi-newlib build-essential git

PICO_DIR="$HOME/pico"
mkdir -p "$PICO_DIR"
cd "$PICO_DIR"

if [ ! -d "pico-sdk" ]; then
    echo "Cloning Pico SDK..."
    git clone https://github.com/raspberrypi/pico-sdk.git
    cd pico-sdk
    git submodule update --init
else
    echo "Pico SDK already exists"
fi

export PICO_SDK_PATH="$PICO_DIR/pico-sdk"

if ! grep -q "PICO_SDK_PATH" "$HOME/.bashrc"; then
    echo "export PICO_SDK_PATH=$PICO_SDK_PATH" >> "$HOME/.bashrc"
fi

echo ""
echo "Setup complete!"
echo "Run: source ~/.bashrc"
echo "Then: cd $(pwd) && mkdir build && cd build && cmake .. && make"
