#!/bin/sh

log=output/qemu_test.log
: > "$log" || exit 1

qemu-system-riscv64 \
	-M virt \
	-m 512M \
	-nographic \
	-kernel Image \
	-drive file=riscv.img,format=raw,if=none,id=hd0 \
	-device virtio-blk-device,drive=hd0 \
	-append "root=/dev/vda rw console=ttyS0" \
	-fsdev local,security_model=passthrough,id=fsdev0,path="$1" \
	-device virtio-9p-pci,id=fs0,fsdev=fsdev0,mount_tag=hostshare \
	-gdb tcp::1234 \
	-snapshot \
	-monitor none \
	-serial "file:$log" &
pid=$!
trap 'kill "$pid" 2>/dev/null; wait "$pid" 2>/dev/null' EXIT
trap 'exit 1' HUP INT TERM

# The guest stays at the console after run_compile.sh reports its result.
while kill -0 "$pid" 2>/dev/null && ! grep -aqE 'selfhost: test (OK|fail)' "$log"; do
	sleep 1
done

grep -a 'selfhost: test OK' "$log"
