# Debugging MegaXE over JTAG on Linux

MegaXE connects the ESP32-WROVER-E's standard JTAG signals directly to GPIOs
12–15. JTAG is separate from UART0 logging: use JTAG for breakpoints and memory
inspection, and UART0/J18 at 460800 baud for FujiNet and SIO log messages.

## Probe choice

Use the **SEGGER J-Link** if possible. PlatformIO and Espressif OpenOCD support
it directly, and the MegaXE build selects `debug_tool = jlink`.

An Intel/Altera USB-Blaster can be used by a manually launched OpenOCD build
which includes the `usb_blaster` adapter driver. A Xilinx Platform Cable needs
an OpenOCD build with the appropriate Xilinx adapter driver. These probes are
not selectable as built-in PlatformIO ESP32 debug tools, so the instructions
below treat them as advanced/manual alternatives. They also cannot debug the
ESP32 through the FPGA JTAG chain unless the board actually routes that chain;
connect to the ESP32 JTAG nets listed below.

## Wiring

The ESP32 and probe must share ground. Configure the probe for **3.3 V target
I/O**; do not feed 5 V into any ESP32 signal. The probe should sense the target's
3.3 V supply rather than power the MegaXE.

| JTAG signal | ESP32 GPIO | U34 module pad | J-Link signal |
| --- | ---: | ---: | --- |
| TMS | GPIO14 | 13 | TMS |
| TDI | GPIO12 | 14 | TDI |
| TCK | GPIO13 | 16 | TCK |
| TDO | GPIO15 | 23 | TDO |
| Ground | — | 1, 15, 38, or 39 | GND |
| Target reference | 3.3 V | 2 | VTref |

Connect J-Link `nRESET` to `ESP.EN` only if that signal is available on the
debug connector. It is optional because OpenOCD can normally reset the ESP32
under software control. Keep leads short and begin with a low JTAG clock if the
connection is unreliable.

GPIO12 and GPIO15 are ESP32 strapping pins. The debugger must not drive them to
the wrong levels while the ESP32 comes out of reset. If boot fails only while a
probe is attached, disconnect the probe, power-cycle, lower the adapter speed,
and verify that the probe is in high-impedance/reset-safe mode.

## Build and debug with J-Link

Install the SEGGER J-Link Software and Documentation Pack for Linux, including
its udev rules, then install PlatformIO using the normal FujiNet development
setup. Select and build MegaXE:

```bash
./build.sh -s fujinet-atari-esp32-megaxe -y
./build.sh -b
```

Start a PlatformIO debug session from an IDE with PlatformIO support, or from
the repository root with:

```bash
pio debug -e fujinet-atari-esp32-megaxe
```

Useful commands at the PlatformIO/GDB prompt include:

```text
break app_main
continue
info threads
bt
```

If automatic startup cannot find the probe, check it before debugging:

```bash
JLinkExe
```

Select an ESP32 target, JTAG transport, and a conservative initial interface
speed such as 1000 kHz. Also check Linux USB permissions with `lsusb`; do not run
the whole development environment as root to work around missing udev rules.

## Manual OpenOCD: USB-Blaster or Xilinx cable

First confirm that the installed OpenOCD contains a driver for the probe:

```bash
openocd --version
find /usr/share/openocd/scripts/interface -iname '*blaster*' -o -iname '*xilinx*'
```

Use the matching interface configuration reported by that installation and the
ESP32-WROVER board target. For example, an OpenOCD installation that supplies
`interface/altera-usb-blaster.cfg` can be started along these lines:

```bash
openocd \
  -f interface/altera-usb-blaster.cfg \
  -f target/esp32.cfg \
  -c 'adapter speed 1000'
```

Configuration filenames vary between OpenOCD distributions; use the files from
the installed version rather than copying an arbitrary configuration from the
internet. Once OpenOCD is listening, start the Xtensa GDB shipped with the
PlatformIO ESP32 toolchain, load the MegaXE ELF, and attach to port 3333:

```text
file .pio/build/fujinet-atari-esp32-megaxe/firmware.elf
target extended-remote :3333
monitor reset halt
```

If no matching interface file/driver is installed, that cable cannot be used
with that OpenOCD build. Use J-Link rather than replacing PlatformIO's OpenOCD
with an unverified build.

## UART logging alongside JTAG

JTAG does not carry FujiNet log text. Monitor UART0 separately at 460800 baud.
On MegaXE, ESP32 UART0 is connected to the STM32 and also appears on J18. Do not
connect two actively driven USB/UART adapters to UART0 at the same time.

```bash
pio device monitor -b 460800
```

The debug build reports SIO command frames as `CF:`, along with ACK/NAK,
transfer lengths, checksum failures, and high-speed SIO changes. Add
`-D VERBOSE_SIO` temporarily to the MegaXE build flags for payload hex dumps;
the extra output can disturb timing-sensitive debugging.
