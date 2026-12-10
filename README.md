# Genux
## Genux is an operating system focused on the global open-source market, inspired by Linux. Built entirely from scratch without Vibecode.
## folder structures
```text
Genux/
├── .gitignore
├── LICENSE
├── Makefile
├── README.MD
├── linker.ld
└──arch/
|    └──x86/
|        └──x86 basic archives 
|
└──boot/
|    └─basic efi bootloader
└── kernel/
|    ├── kernel.c
|    ├── kernel.h
|    └── libc/
|    |    └── Minimal libc
|    └── terminal/
|            └── terminal archives for shell
|
└── include/
|        └── all of headers
|
└── mm/
     └── memory management
```
## Requeriments
```text
Fasm (Flat Assembler)
Gnu-Efi
Gcc
Gnu binutils
Gnu Make
Git
```
## Technologies
```text
    Assembly X86_64 (Fasm)
    C
    Gnu-Efi
    linker.ld
    Makefile
```
## How to use
```text
    git clone https://github.com/Ryuzaki-Nightmare/Genux.git 
    cd Genux
    make clean && make run
```
##  Ascii of Genux
```
    ______                     
  / ____/__  ____  __  ___  __
 / / __/ _ \/ __ \/ / / / |/_/
/ /_/ /  __/ / / / /_/ />  <  
\____/\___/_/ /_/\__,_/_/|_|  
                              
      
```
