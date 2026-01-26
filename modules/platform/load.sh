#!/bin/bash

KDIR="$(pwd)/../../../../linux-6.18.5"
ARCH="riscv"
LFS="/mnt/lfs"
TOOLS=${LFS}/tools
CROSS_COMPILE=${TOOLS}/bin/riscv64-unknown-linux-gnu-
BOOT="${LFS}/boot"
MOUNT="/mnt/lfs_disk"
PROGRAM="chrdev_usr"
RISCV_IMG="riscv_lfs.img"

prepare_mount() {
    sudo mount ${BOOT}/riscv_lfs.img ${MOUNT}
}

after_mount() {
    sudo umount ${MOUNT}
}

install_app() {
    prepare_mount
    echo "install app to ${MOUNT}/tests"
    sudo mkdir -p ${MOUNT}/tests/
    sudo cp -ar ${PROGRAM} ${MOUNT}/tests/
    after_mount
}

install_module() {
    prepare_mount
    echo "install module to ${MOUNT}"
    sudo make -C "${KDIR}" \
         ARCH="${ARCH}" \
         CROSS_COMPILE="${CROSS_COMPILE}" \
         M="$(pwd)" \
         INSTALL_MOD_PATH="${MOUNT}" \
         modules_install
    after_mount
}

start_qemu() {
    dtc -I dts -O dtb -o qemu-riscv.dtb qemu-riscv.dts
    qemu-system-riscv64 -nographic -machine virt\
        -kernel ${KDIR}/arch/riscv/boot/Image \
        -dtb qemu-riscv.dtb \
        -append "root=/dev/vda rw console=ttyS0" \
        -drive file=${LFS}/boot/riscv_lfs.img,format=raw,id=hd0 \
        -device virtio-blk-device,drive=hd0
}

pack_img() {
    pushd ${BOOT}
    rm -rf ${RISCV_IMG}
    dd if=/dev/zero of=${RISCV_IMG} bs=1M count=4096
    mkfs.ext4 ${RISCV_IMG}
    prepare_mount
    sudo mount ${RISCV_IMG} ${MOUNT}
    sudo cp -a ${LFS}/* ${MOUNT}
    after_mount
    popd
}

show_usage() {
    echo "------------------------------------------"
    echo " RISC-V Driver Development Install Tool"
    echo "------------------------------------------"
    echo "1) Install User Application"
    echo "2) Install Kernel Module"
    echo "3) Install All"
    echo "4) start qemu"
    echo "5) pack lfs files to .img"
    echo "q) Quit"
    echo "------------------------------------------"
}

while true; do
    if [ ! -d "${LFS}" ]; then
        echo "${LFS} is missing"
        exit 1
    fi

    if [ ! -d "${MOUNT}" ]; then
        echo "${MOUNT} is missing"
        exit 1
    fi

    show_usage
    read -p "select [1-5/q]" choice
    case $choice in
        1)
            install_app
            ;;
        2)
            install_module
            ;;
        3)
            install_app
            install_module
            ;;
        4)
            start_qemu
            exit 0
            ;;
        5)
            pack_img
            ;;
        q|Q)
            exit 0
            ;;
        *)
            echo "invalid selection"
            ;;
    esac
    sync
done
