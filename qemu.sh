#!/bin/sh
set -e
. ./iso.sh $1

qemu-system-$(./target-triplet-to-arch.sh $HOST) -m 512 -cdrom myos.iso
