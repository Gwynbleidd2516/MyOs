#!/bin/sh
set -e
. ./build.sh $1

mkdir -p isodir
mkdir -p isodir/boot
mkdir -p isodir/boot/grub

cp $SYSROOT/boot/myos.kernel isodir/boot/myos.kernel
cat > isodir/boot/grub/grub.cfg << EOF
menuentry "MyOs (made by Nikita Vyaznikov)" {
	multiboot /boot/myos.kernel
}
EOF
grub-mkrescue -o myos.iso isodir
