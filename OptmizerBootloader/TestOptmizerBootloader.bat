@echo off
nasm -f bin optmizer.asm -o optmizer.bin
qemu-system-x86_64 -drive format=raw,file=optmizer.bin
pause