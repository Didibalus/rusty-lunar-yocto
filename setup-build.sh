#!/bin/bash
set -e

source sources/poky/oe-init-build-env build

# Auto-add Rusty Lunar layer + configs
bitbake-layers add-layer ../sources/meta-rusty-lunar
ln -sf ../sources/meta-rusty-lunar/conf/rusty-lunar.conf conf/local.conf
ln -sf ../sources/meta-rusty-lunar/conf/bblayers.conf conf/bblayers.conf

echo "Build environment configured!"
echo "You could now try: bitbake core-image-minimal"
