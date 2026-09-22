IMAGE_INSTALL:append = " \
    kernel-devsrc \
    module-init-tools \
    kmod \
    wifi-autoconnect \
    gcc \
    make \
    bc \
    bison \
    flex \
    packagegroup-core-buildessential \
    opkg \
"

ROOTFS_POSTPROCESS_COMMAND += "create_kernel_symlink; "

# Force kernel source symlink
create_kernel_symlink() {
    ln -sf /usr/src/kernel-${KERNEL_VERSION} ${IMAGE_ROOTFS}/lib/modules/${KERNEL_VERSION}/build
}
