#!/bin/bash
set -euo pipefail

# Konfigurasi Direktori
BASE_DIR="/run/media/skydash/6bd2b513-8e33-4276-9263-ed5c1a288635/skydash/Documents/webcam"
RELEASE_DIR="/run/media/skydash/6bd2b513-8e33-4276-9263-ed5c1a288635/skydash/Documents/webcam apps"

echo "=== Memulai Build Release Webcam Apps ==="

# Bersihkan direktori release sebelumnya terkait Linux build
rm -rf "$RELEASE_DIR/WebcamReceiver-Linux"
rm -rf "$RELEASE_DIR/WebcamServer-Linux"
mkdir -p "$RELEASE_DIR"

# Build Client
echo "[+] Membangun Klien (Webcam Receiver)..."
cd "$BASE_DIR/client"
rm -rf build
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)

# Build Server
echo "[+] Membangun Server (Webcam Server)..."
cd "$BASE_DIR/server"
rm -rf build
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)

# --- Packaging untuk Linux (Arch / Debian / Windows) ---
echo "[+] Mengumpulkan File Rilis (Linux)..."

# Packaging Client
mkdir -p "$RELEASE_DIR/WebcamReceiver-Linux"
cp "$BASE_DIR/client/build/WebcamReceiver" "$RELEASE_DIR/WebcamReceiver-Linux/"
cp "$RELEASE_DIR/webcam-logo.png" "$RELEASE_DIR/WebcamReceiver-Linux/icon.png"

cat << 'EOF' > "$RELEASE_DIR/WebcamReceiver-Linux/webcam-receiver.desktop"
[Desktop Entry]
Name=Webcam Receiver
Comment=Control Laptop Webcam Streaming
Exec=./WebcamReceiver
Icon=./icon.png
Terminal=false
Type=Application
Categories=Utility;
EOF
chmod +x "$RELEASE_DIR/WebcamReceiver-Linux/webcam-receiver.desktop"

# Packaging Server
mkdir -p "$RELEASE_DIR/WebcamServer-Linux"
cp "$BASE_DIR/server/build/WebcamServer" "$RELEASE_DIR/WebcamServer-Linux/"
cp "$RELEASE_DIR/webcam-logo.png" "$RELEASE_DIR/WebcamServer-Linux/icon.png"

cat << 'EOF' > "$RELEASE_DIR/WebcamServer-Linux/webcam-server.desktop"
[Desktop Entry]
Name=Webcam Server
Comment=Broadcast Laptop Webcam
Exec=./WebcamServer
Icon=./icon.png
Terminal=false
Type=Application
Categories=Utility;
EOF
chmod +x "$RELEASE_DIR/WebcamServer-Linux/webcam-server.desktop"

# Membuat Archive Tarball
echo "[+] Memaketkan Tarball (.tar.gz) untuk GitHub Release..."
cd "$RELEASE_DIR"
tar -czvf WebcamReceiver-Linux-x86_64.tar.gz WebcamReceiver-Linux/
tar -czvf WebcamServer-Linux-x86_64.tar.gz WebcamServer-Linux/

# Konfirmasi CMake mingw-w64 cross build for windows placeholder
echo ""
echo "=========================================================="
echo "Build C++ Linux (Arch/Debian) selesai!"
echo "Hasil build bisa ditemukan di: $RELEASE_DIR"
echo "Untuk build Windows (.exe), pastikan toolchain 'mingw-w64'"
echo "dan paket 'mingw-w64-qt6-base' sudah terinstal di Arch,"
echo "lalu gunakan script: build_release_windows.sh"
echo "=========================================================="
