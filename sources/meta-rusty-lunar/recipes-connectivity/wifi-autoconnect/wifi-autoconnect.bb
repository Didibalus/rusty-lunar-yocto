SUMMARY = "RPi3 WiFi Auto-Connect (SysV init)"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "\
    file://S99wifi \
    file://wpa_supplicant.conf \
"

do_install() {
    install -d ${D}${sysconfdir}/init.d
    install -m 0755 ${WORKDIR}/S99wifi ${D}${sysconfdir}/init.d/S99wifi

    install -d ${D}${sysconfdir}/rc3.d
    ln -sf ../init.d/S99wifi ${D}${sysconfdir}/rc3.d/S99wifi

    install -d ${D}${sysconfdir}/rc5.d
    ln -sf ../init.d/S99wifi ${D}${sysconfdir}/rc5.d/S99wifi

    install -d ${D}${sysconfdir}
    install -m 0600 ${WORKDIR}/wpa_supplicant.conf ${D}${sysconfdir}/wpa_supplicant.conf
}

FILES:${PN} += "\
    ${sysconfdir}/init.d/S99wifi \
    ${sysconfdir}/rcS.d/S99wifi \
    ${sysconfdir}/wpa_supplicant.conf \
"
