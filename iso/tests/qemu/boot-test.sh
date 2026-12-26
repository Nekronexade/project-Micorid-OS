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
    if [[ -n "${QEMU_TEST_LOG:-}" ]]; then
        mkdir -p "$(dirname "$QEMU_TEST_LOG")"
        [[ ! -f "$SERIAL" ]] || cp "$SERIAL" "$QEMU_TEST_LOG"
    fi
    rm -rf "$TMP"
}
trap cleanup EXIT

# Validate the optical boot catalog, then let QEMU execute the ISO's own
# El Torito bootloader. Do not inject a kernel/initrd: that would bypass
# GRUB/ISOLINUX and would not test whether the ISO is actually bootable.
xorriso -indev "$ISO" -report_el_torito as_mkisofs >"$TMP/el-torito.txt" 2>&1
grep -qi "El Torito" "$TMP/el-torito.txt" || {
    cat "$TMP/el-torito.txt" >&2
    echo "ISO has no readable El Torito boot catalog." >&2
    exit 1
}
if [[ -c /dev/kvm && -r /dev/kvm && -w /dev/kvm ]]; then
    ACCEL=(-enable-kvm)
    echo "QEMU acceleration: KVM"
else
    ACCEL=(-accel tcg,thread=multi)
    echo "QEMU acceleration: TCG"
fi
echo "Booting the ISO through its El Torito optical bootloader in QEMU..."
qemu-system-x86_64 \
    "${ACCEL[@]}" \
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
    -boot order=d,strict=on \
    -cdrom "$ISO" &
QEMU_PID=$!
deadline=$((SECONDS + ${QEMU_TIMEOUT_SECONDS:-900}))
while (( SECONDS < deadline )); do
    if grep -q "MICORID_QEMU_BOOTCHECK:PASS" "$SERIAL" 2>/dev/null; then
        echo "QEMU optical ISO boot and live desktop smoke test passed."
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
echo "Timed out waiting for the Micorid Plasma desktop after optical ISO boot." >&2
[[ ! -f "$SERIAL" ]] || cat "$SERIAL" >&2
exit 1
