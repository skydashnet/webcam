#!/bin/bash
set -euo pipefail

# Skrip ini mengasumsikan paket Arch Linux: mingw-w64-gcc mingw-w64-cmake mingw-w64-qt6-base terinstal
BASE_DIR="/run/media/skydash/6bd2b513-8e33-4276-9263-ed5c1a288635/skydash/Documents/webcam"
RELEASE_DIR="/run/media/skydash/6bd2b513-8e33-4276-9263-ed5c1a288635/skydash/Documents/webcam apps"

echo "=== Memulai Build Release Windows (Cross-Compile) ==="
mkdir -p "$RELEASE_DIR"

if ! command -v x86_64-w64-mingw32-cmake &> /dev/null; then
    echo "ERROR: Toolchain x86_64-w64-mingw32-cmake tidak ditemukan."
    echo "Pasang paket mingw-w64 (misal yay -S mingw-w64-qt6-base)."
    echo "Lewati build Windows untuk sekarang."
    exit 0
fi

# Build Client Windows
echo "[+] Membangun Klien WIndows (Webcam Receiver)..."
cd "$BASE_DIR/client"
rm -rf build_win
x86_64-w64-mingw32-cmake -B build_win -DCMAKE_BUILD_TYPE=Release
cmake --build build_win -j$(nproc)

# Build Server Windows
echo "[+] Membangun Server Windows (Webcam Server)..."
cd "$BASE_DIR/server"
rm -rf build_win
x86_64-w64-mingw32-cmake -B build_win -DCMAKE_BUILD_TYPE=Release
cmake --build build_win -j$(nproc)

# Mengumpulkan
echo "[+] Mengumpulkan File Rilis (Windows)..."
mkdir -p "$RELEASE_DIR/WebcamReceiver-Windows"
cp "$BASE_DIR/client/build_win/WebcamReceiver.exe" "$RELEASE_DIR/WebcamReceiver-Windows/" || true
cp "$RELEASE_DIR/webcam-logo.png" "$RELEASE_DIR/WebcamReceiver-Windows/icon.png"

mkdir -p "$RELEASE_DIR/WebcamServer-Windows"
cp "$BASE_DIR/server/build_win/WebcamServer.exe" "$RELEASE_DIR/WebcamServer-Windows/" || true
cp "$RELEASE_DIR/webcam-logo.png" "$RELEASE_DIR/WebcamServer-Windows/icon.png"

echo "[+] Memaketkan Zip (.zip) untuk GitHub Release..."
cd "$RELEASE_DIR"
if command -v zip &> /dev/null; then
    zip -r WebcamReceiver-Windows-x64.zip WebcamReceiver-Windows/
    zip -r WebcamServer-Windows-x64.zip WebcamServer-Windows/
else
    echo "WARNING: Paket 'zip' tidak ada, gagal mem-bundle .zip"
fi

echo "Build Windows selesai!"
