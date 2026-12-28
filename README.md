# spinning-ascii-donut

A spinning 3D donut drawn with text characters in the terminal, in C.

**Created:** September 2026  
**Last changed:** 18 September 2026

## About

The program calculates points on the surface of a torus, rotates them around two axes and projects them onto a 40 by 40 character screen. A z-buffer keeps only the closest point for each character. How directly a point faces the light decides which of 12 characters is drawn, from `.` to `@`.

## Tools and libraries

- GCC
- C math library

## Building

```
gcc main.c -o main -lm
```

## Usage

```
$ ./main
```

Use a terminal at least 40 columns wide and 41 rows high. Press Ctrl+C to quit.

## To do

- Colour, using ANSI escape codes.

## Known bugs

- The screen isn't cleared at the start, so old terminal text can stay visible around the donut.

## Credits

The program closely follows Andy Sloane's article [Donut math: how donut.c works](https://www.a1k0n.net/2011/07/20/donut-math.html).
