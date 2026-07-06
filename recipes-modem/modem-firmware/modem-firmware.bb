SUMMARY = "Modem firmware files"
DESCRIPTION = "Installs modem firmware images under /firmware/image."
LICENSE = "CLOSED"

SRC_URI = "file://image/;subdir=firmware-src"

S = "${WORKDIR}"
PACKAGE_ARCH = "${MACHINE_ARCH}"

INHIBIT_DEFAULT_DEPS = "1"
INHIBIT_PACKAGE_DEBUG_SPLIT = "1"
INHIBIT_PACKAGE_STRIP = "1"

INSANE_SKIP:${PN} += "arch already-stripped"

do_install() {
    install -d ${D}/firmware/image
    install -m 0755 ${WORKDIR}/firmware-src/image/* ${D}/firmware/image/
    rm -f ${D}/firmware/image/.gitkeep
}

FILES:${PN} += "/firmware /firmware/image /firmware/image/*"