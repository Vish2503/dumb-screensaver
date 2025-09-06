# dumb-screensaver

A simple C program **in the shape of the DVD logo** that recreates the classic bouncing DVD logo screensaver in your terminal!
The logo bounces around the screen and changes color every time it hits a wall.

![code](./screenshots/code.png)
![screencap](./screenshots/screencap.gif)

## Quick Start

```bash
> make
> ./dvd
```

or alternatively, use the compilation command from the final comment in the source code:

```bash
> gcc dvd.c -o dvd -include signal.h -include stdio.h -include sys/ioctl.h \
                                     -include stdlib.h -include unistd.h
> ./dvd
```

Press `Ctrl+C` to exit gracefully.

## How it works

1. Started with a straightforward implementation: [dvd.original.c](./dvd.original.c)

2. Obfuscate manually:

    - Remove all #include statements
    - Shorten variable names to one character
    - This gets us to: [manual_obfuscate.c](./obfuscator/manual_obfuscate.c)

3. Automate the shaping with [obfuscator.c](./obfuscator/obfuscator.c):

    - Load a resized DVD logo image ([DVD_logo_resized.png](./obfuscator/DVD_logo_resized.png)) into a boolean array
    - Iterate through the boolean array and print a space in case of `0` and a source code token in case of `1`
    - Append comments which then I manually later replaced with the compilation command

4. Result [dvd.c](./dvd.c):
   - A program that _looks like the DVD logo in source code_ and _runs the DVD logo Screensaver in the terminal_ when compiled.

## References

-   [Tsoding qlock video](https://www.youtube.com/watch?v=plFwBqBYpcY)
-   [donut.c](https://www.a1k0n.net/2006/09/15/obfuscated-c-donut.html)

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
