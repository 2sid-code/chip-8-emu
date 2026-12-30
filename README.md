# CHIP-8 Emulator

A terminal-based CHIP-8 emulator written in C11. It renders a 64x32 display using ANSI escape sequences and Unicode Half Blocks. It handles input via the `kitty protocol` and audio via `miniaudio`.

The project runs with very low resource usage at around `5MB` of RAM. Furthermore, it also features savestate loading. [ NOTE: Bug in v1.1.0 blocks interrupts and by extension savestates. ]

## Project layout

* `main.c` - Entry point, machine setup, execution loop, and memory dump output (`dump`)
* `components.h`, `components.c` - `machine` state, font loading, `rom.bin` loader, and initialization
* `instructions.h`, `instructions.c` - Opcode decode/execute loop and sprite rendering
* `display.h`, `display.c` - 64x32 framebuffer, XOR pixel updates, and half-block ANSI output
* `keyboard.h`, `keyboard.c` - Raw/non-blocking `termios` input, hold-expiration tracking, and cleanup
* `stack.h`, `stack.c` - 16-entry call stack
* `timers.h`, `timers.c` - Detached `thrd_t` worker for delay and sound registers
* `audio.h`, `miniaudio.h`, `audio.c` - Uses `miniaudio` to provide audio for the emulator.
* `Makefile` - Build, debug, sanitizer, and clean targets

## Building

```bash
make

```

Other targets:

```bash
make debug      # -O0 -g3
make asan       # AddressSanitizer + UndefinedBehaviorSanitizer
make tsan       # ThreadSanitizer
make clean      # Remove build artifacts and ./app
make distclean  # Also remove dump

```

## Running

Download your desired ROM, then run:

```bash
./app <path>

```

To resume a previous interrupted ROM ( CTRL + C ), run:

```bash
./app resume

```

## Key mapping

| CHIP-8 | Keyboard | CHIP-8 | Keyboard |
| --- | --- | --- | --- |
| 1, 2, 3, C | 1, 2, 3, 4 | 7, 8, 9, E | A, S, D, F |
| 4, 5, 6, D | Q, W, E, R | A, 0, B, F | Z, X, C, V |


## Showcase


![IBM](assets/IBM.png)

---

![Pong](assets/Pong.png)

## License
Copyright (C) 2026 Siddharth.

This project is licenced under the [GPL 3.0 License](LICENSE)
