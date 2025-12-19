# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Repository Overview

This is a dual-architecture embedded system project combining:
1. **ARM bare-metal firmware** for FS4412 (Exynos 4412 SoC)
2. **Qt5 GUI application** for PC host with speech recognition and serial communication

The two projects communicate via serial port: the Qt application sends commands to control the ARM board.

## Project Structure

```
Demo/
├── fs4412-project-full/    # ARM bare-metal firmware
│   ├── driver/              # Hardware drivers (LED, UART, PWM, DRM, music)
│   ├── start/               # Boot assembly code (start.S)
│   ├── include/             # Exynos 4412 register definitions
│   ├── lib/                 # ARM cross-compile libraries
│   ├── main.c               # Firmware entry point
│   ├── Makefile             # Build system
│   ├── config.mk            # Driver object list
│   └── run.sh               # Deploy script
│
└── pro/                     # Qt5 desktop application
    ├── widget.{h,cpp,ui}    # Main UI controller
    ├── serialport.{h,cpp}   # Serial port communication
    ├── audiocapture.{h,cpp} # Audio recording
    ├── httppost.{h,cpp}     # Baidu speech API client
    ├── main.cpp             # Qt application entry
    └── pro.pro              # Qt project file
```

## Build Commands

### ARM Firmware (fs4412-project-full/)

**Build firmware:**
```bash
cd fs4412-project-full
make
```
This generates:
- `fs4412.elf` - ELF executable with symbols
- `fs4412.bin` - Raw binary for deployment

**Deploy to board:**
```bash
./run.sh
```
Copies `fs4412.bin` to TFTP boot directory at `~/fs4412/tftpboot/`

**Clean build:**
```bash
make clean
```

**Cross-compilation toolchain:** `arm-none-eabi-gcc` (bare-metal ARM)

### Qt Application (pro/)

**Build:**
```bash
cd pro
qmake pro.pro
make
```

**Required Qt modules:**
- Qt5Core, Qt5Gui, Qt5Widgets
- Qt5SerialPort
- Qt5Multimedia
- Qt5Network

**C++ standard:** C++11

## Architecture Details

### ARM Firmware Architecture

**Memory Layout:**
- Code loaded at `0x40000000` (DDR start address)
- Boot sequence: `start.S` → `main()`

**Driver Layer:**
All drivers located in `driver/` directory with consistent interface pattern:
- `led.c` - GPIO LED control (4 LEDs, init/on/off)
- `uart.c` - Serial communication with Qt host
- `pwm.c` - PWM signal generation
- `music.c` - Audio playback via PWM
- `drm.c` - Display/graphics driver

**Register Access:**
Hardware registers defined in `include/exynos_4412.h` using macro:
```c
#define __REG(x) (*(volatile unsigned int *)(x))
```

**Build System:**
- `Makefile` handles linking with custom linker script (`-Ttext=0x40000000`)
- `config.mk` lists all driver objects to link
- Static linking with: libc, libm, libnosys, libgcc

### Qt Application Architecture

**Component Hierarchy:**
```
Widget (main controller)
├── Serialport      - Serial communication to ARM board
├── audiocapture    - Audio recording (QAudioInput → PCM file)
└── httppost        - HTTP client for Baidu Speech API
```

**Serial Protocol:**
- Widget sends commands: "1", "2", "3" to control ARM board
- Serialport manages QSerialPort lifecycle

**Speech Recognition Flow:**
1. User presses button → start recording to `F://1.pcm`
2. User releases → stop recording
3. Read PCM file → Base64 encode
4. HTTP POST to Baidu Speech API
5. Parse JSON response → display recognized text

**Baidu API Integration:**
- OAuth token endpoint: `baiduTokenUrl`
- Speech recognition endpoint: `baiduSpeechurl`
- Credentials embedded in `httppost.h` (client_id/secret)

## Key Implementation Notes

### ARM Firmware Development

**Adding new drivers:**
1. Create `driver/new_driver.c` with init/control functions
2. Add `driver/new_driver.o` to `config.mk`
3. Declare extern functions in `main.c`
4. Make will automatically compile and link

**Modifying boot code:**
- `start/start.S` runs first - sets up stack, jumps to main
- Must preserve register context for C runtime

**Register configuration:**
- Always use `__REG()` macro from `exynos_4412.h`
- Refer to Exynos 4412 datasheet for register addresses/bits

### Qt Application Development

**Serial port configuration:**
- Managed entirely in `Serialport` class
- Must call `openser()` before `writetoA9()`

**Audio recording:**
- Format: PCM, raw audio bytes
- Default path: `F://1.pcm` (hardcoded)
- Must start/stop capture pairs to avoid leaks

**HTTP requests:**
- Synchronous blocking calls in `httppost::postMSG()`
- Response parsing uses `QJsonDocument` for Baidu API responses

**UI signals:**
- Button pressed/released events control recording lifecycle
- Direct coupling between UI and hardware via serial commands

## Known Constraints

- ARM firmware has no OS - bare-metal only, no heap allocator by default
- Qt app hardcodes audio file path to `F://1.pcm`
- Baidu API credentials are committed in source (security issue)
- No error recovery if serial port disconnects
- ARM board deployment requires TFTP server setup at `~/fs4412/tftpboot/`
