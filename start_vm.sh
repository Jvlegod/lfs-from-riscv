qemu-system-riscv64 \
  -nographic -machine virt,pflash0=pflash0,pflash1=pflash1 \
  -cpu rva23s64 \
  -smp 4 -m 4G \
  -blockdev node-name=pflash0,driver=file,read-only=on,filename=EFI/RISCV_VIRT_CODE.fd \
  -blockdev node-name=pflash1,driver=file,filename=EFI/RISCV_VIRT_VARS.fd \
  -drive file=qemu-virt_riscv64.raw,format=raw,id=hd0,if=none \
  -device virtio-blk-device,drive=hd0 \
