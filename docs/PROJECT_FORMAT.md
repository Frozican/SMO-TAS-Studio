# Project file format

The first format is a line-oriented UTF-8 text format with the .smostas extension.

- Header: SMOTAS 1
- Project name: one line encoded with C++ quoted-string syntax
- Frame count: one unsigned integer
- Each frame: buttons, left stick X/Y, right stick X/Y, motion X/Y/Z

All numeric values are decimal. Stick and motion values are signed 16-bit integers. The button field is a 32-bit bitmask. The format is intentionally easy to inspect and version.

Version 1 does not contain game state, savestates, memory watches, or emulator-specific data.
