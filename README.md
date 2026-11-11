# CHIP8-emulator

CHIP-8 Virtual Machine, written in C.

## Description

This is a basic, unpretentious implementation of a CHIP-8 VM. It is based upon the description made of the machine on Wikipedia, and implements this whole spec, apart from opcode `0NNN`, for the reason that this program is not intended to run on a COSMAC VIP. This program can run CHIP-8 ROMs, and provides rudimentary monitoring of the chip's internal memory through the terminal.

## Getting Started

### Dependencies

This program requires linking against SDL2. For informations about installing the library, see this [wiki page](https://wiki.libsdl.org/SDL2/Installation).

### Compatibility

This program was only tested on Devuan GNU/Linux 6 "excalibur". It should work properly on any GNU/Linux distribution. Other systems are untested.

### Installing

To try out this program for yourself, you can simply clone this repository, and use the provided makefile with GNU Make.

### Executing program

To run the emulator, invoke it from your terminal, passing in the ROM you want it to execute as argument, such as :
```
./ch8 path/to/rom.ch8
```

## License

This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License along with this program.  If not, see <https://www.gnu.org/licenses/>.


## Acknowledgments

* I was inspired to start this project after seeing this [YouTube video](https://youtu.be/YtSgV3gY3fs).

* As stated in introduction, the whole implementation is based upon the VM desciption from the [CHIP-8 Wikipedia page](https://en.wikipedia.org/wiki/CHIP-8).
