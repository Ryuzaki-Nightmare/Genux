#!/bin/bash
set -euo pipefail
if [ "$(id -u)" -ne 0 ]; then
    echo "Error: run it with sudo :  su -c \"bash $0\""
    exit 1
fi
if command -v apt-get >/dev/null; then # Debian, Ubuntu, Mint
    apt-get update
    apt-get install -y gnu-efi gcc make binutils fasm qemu-system-x86 ovmf

elif command -v pacman >/dev/null; then # Arch, Manjaro
    pacman -Sy --needed --noconfirm gnu-efi gcc make binutils fasm qemu-system-x86 edk2-ovmf

elif command -v dnf >/dev/null; then # Fedora
    dnf install -y gnu-efi gnu-efi-devel gcc make binutils qemu-system-x86 edk2-ovmf
    dnf install -y fasm || echo
elif command -v zypper >/dev/null; then # openSUSE
    zypper --non-interactive install gnu-efi gcc make binutils qemu-x86 qemu-ovmf-x86_64
    zypper --non-interactive install fasm
else
    echo "error"
    exit 1
fi

if ! command -v fasm >/dev/null; then
    FASM_VER="1.73.32"
    cd /tmp
    if command -v wget >/dev/null; then
        wget -O fasm.tgz "https://flatassembler.net/fasm-$FASM_VER.tgz"
    else
        curl -L -o fasm.tgz "https://flatassembler.net/fasm-$FASM_VER.tgz"
    fi
    tar xf fasm.tgz
    if [ -f fasm/fasm.x64 ]; then
        install -m 755 fasm/fasm.x64 /usr/local/bin/fasm
    else
        install -m 755 fasm/fasm /usr/local/bin/fasm
    fi
fi

# ---------- 4. Mostra o que foi instalado ----------
echo
echo "Installed:"
gcc --version | head -n1
ld --version | head -n1
make --version | head -n1
fasm 2>&1 | head -n1 || true
qemu-system-x86_64 --version | head -n1
[ -f /usr/include/efi/efi.h ] && echo "gnu-efi: /usr/include/efi/efi.h OK"
