#!/bin/bash
set -e

source sources/poky/oe-init-build-env build

rm -f conf/local.conf conf/bblayers.conf
ln -sf ../../sources/meta-rusty-lunar/conf/rusty-lunar.conf conf/local.conf
ln -sf ../../sources/meta-rusty-lunar/conf/bblayers.conf conf/bblayers.conf

#sleep 1
#bitbake-layers add-layer ../sources/meta-rusty-lunar

echo "Build environment configured!"
echo "You could now try: bitbake core-image-minimal"

exec bash
