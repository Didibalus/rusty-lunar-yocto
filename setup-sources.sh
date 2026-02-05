#!/bin/bash
set -e

echo "Cloning external meta layers..."

git clone -b nanbield --depth 1 git://git.yoctoproject.org/poky sources/poky

git clone -b nanbield --depth 1 git://git.openembedded.org/meta-openembedded sources/meta-openembedded

git clone -b nanbield --depth 1 https://github.com/agherzan/meta-raspberrypi.git sources/meta-raspberrypi

echo "All layers cloned!"
