# CHIP-8 Emulator

A terminal-based CHIP-8 emulator written in C11. It renders a 64x32 display using ANSI escape sequences and Unicode half-block characters, reads raw keyboard input via `termios`, and runs a detached worker thread for timers.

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

Place a ROM at `rom.bin` in the working directory, then run:

```bash
./app

```

## Key mapping

| CHIP-8 | Keyboard | CHIP-8 | Keyboard |
| --- | --- | --- | --- |
| 1, 2, 3, C | 1, 2, 3, 4 | 7, 8, 9, E | A, S, D, F |
| 4, 5, 6, D | Q, W, E, R | A, 0, B, F | Z, X, C, V |
