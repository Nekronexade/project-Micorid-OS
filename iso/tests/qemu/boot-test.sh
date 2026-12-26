#!/usr/bin/env bash
set -Eeuo pipefail
if [[ $# -ne 1 ]]; then
    echo "Usage: $0 /path/to/micorid-live.iso" >&2
    exit 2
fi
ISO=$(realpath "$1")
[[ -s "$ISO" ]] || { echo "ISO is missing or empty: $ISO" >&2; exit 2; }
for tool in qemu-system-x86_64 xorriso grep; do
    command -v "$tool" >/dev/null || { echo "Missing required test tool: $tool" >&2; exit 2; }
done
TMP=$(mktemp -d)
SERIAL="$TMP/serial.log"
QEMU_PID=""
cleanup() {
    if [[ -n "$QEMU_PID" ]] && kill -0 "$QEMU_PID" 2>/dev/null; then
        kill "$QEMU_PID" 2>/dev/null || true
        wait "$QEMU_PID" 2>/dev/null || true
    fi
    if [[ -n "\${QEMU_TEST_LOG:-}" ]]; then
        mkdir -p "$(dirname "$QEMU_TEST_LOG")"
        [[ ! -f "$SERIAL" ]] || cp "$SERIAL" "$QEMU_TEST_LOG"
    fi
    rm -rf "$TMP"
}
trap cleanup EXIT
xorriso -indev "$ISO" -report_el_torito as_mkisofs >"$TMP/el-torito.txt" 2>&1
grep -qi "El Torito" "$TMP/el-torito.txt" || {
    cat "$TMP/el-torito.txt" >&2
    echo "ISO has no readable El Torito boot catalog." >&2
    exit 1
}
xorriso -osirrox on -indev "$ISO" \
    -extract /live/vmlinuz "$TMP/vmlinuz" \
    -extract /live/initrd.img "$TMP/initrd.img" >"$TMP/xorriso.log" 2>&1
[[ -s "$TMP/vmlinuz" && -s "$TMP/initrd.img" ]] || {
    cat "$TMP/xorriso.log" >&2
    echo "Could not extract the live kernel and initramfs from the ISO." >&2
    exit 1
}
if [[ -c /dev/kvm && -r /dev/kvm && -w /dev/kvm ]]; then
    ACCEL=(-enable-kvm)
    echo "QEMU acceleration: KVM"
else
    ACCEL=(-accel tcg,thread=multi)
    echo "QEMU acceleration: TCG"
fi
CMDLINE="boot=live components username=micorid hostname=micorid live-config.user-default-groups=sudo,audio,video,plugdev,netdev locales=en_US.UTF-8 keyboard-layouts=us console=ttyS0,115200n8 micorid.qemu-test=1"
echo "Starting Debian live kernel in QEMU..."
qemu-system-x86_64 \
    "\${ACCEL[@]}" \
    -machine pc \
    -cpu max \
    -m 3072 \
    -smp 2 \
    -vga std \
    -display none \
    -serial "file:$SERIAL" \
    -monitor none \
    -no-reboot \
    -no-shutdown \
    -cdrom "$ISO" \
    -kernel "$TMP/vmlinuz" \
    -initrd "$TMP/initrd.img" \
    -append "$CMDLINE" &
QEMU_PID=$!
deadline=$((SECONDS + \${QEMU_TIMEOUT_SECONDS:-600}))
while (( SECONDS < deadline )); do
    if grep -q "MICORID_QEMU_BOOTCHECK:PASS" "$SERIAL" 2>/dev/null; then
        echo "QEMU live desktop smoke test passed."
        exit 0
    fi
    if grep -q "MICORID_QEMU_BOOTCHECK:FAIL" "$SERIAL" 2>/dev/null; then
        echo "QEMU guest reported a desktop boot failure:" >&2
        cat "$SERIAL" >&2
        exit 1
    fi
    if ! kill -0 "$QEMU_PID" 2>/dev/null; then
        echo "QEMU exited before the live desktop check completed." >&2
        [[ ! -f "$SERIAL" ]] || cat "$SERIAL" >&2
        exit 1
    fi
    sleep 3
done
echo "Timed out waiting for the Micorid Plasma desktop in QEMU." >&2
[[ ! -f "$SERIAL" ]] || cat "$SERIAL" >&2
exit 1
