# Project 3 - Auto-Cooler on STM32F401

Bare-metal closed-loop temperature control system for STM32F401. The project is split into MCAL, HAL, and application layers and does not use STM HAL drivers.

## Connections

The pinout is centralized in `include/app/project_config.h`.

### STM32 Signal Connections

| Function | STM32F401 Pin | Peripheral/Mode | Connect To |
| --- | --- | --- |
| LM35 analog output | PA0 | ADC1_IN0 analog input | LM35 `Vout` |
| DC fan PWM control | PA6 | TIM3_CH1 AF2 PWM output | MOSFET/transistor gate/base driver input |
| LCD RS | PB0 | GPIO output | LCD1602 `RS` |
| LCD EN | PB1 | GPIO output | LCD1602 `E` / `EN` |
| LCD D4 | PB4 | GPIO output | LCD1602 `D4` |
| LCD D5 | PB5 | GPIO output | LCD1602 `D5` |
| LCD D6 | PB6 | GPIO output | LCD1602 `D6` |
| LCD D7 | PB7 | GPIO output | LCD1602 `D7` |
| Alarm LED | PA5 | GPIO output | LED series resistor input |

### LM35 Temperature Sensor

| LM35 Pin | Connect To |
| --- | --- |
| `Vs` / `Vcc` | 3.3 V |
| `GND` | Common ground |
| `Vout` | STM32 `PA0` / `ADC1_IN0` |

Place a 100 nF capacitor close to the LM35 supply pins if readings are noisy. The firmware assumes `Vref = 3.3 V`; update `LM35_VREF_MV` in `include/app/project_config.h` if your ADC reference is different.

### LCD1602 in 4-Bit Mode

| LCD1602 Pin | Connect To |
| --- | --- |
| `VSS` | Ground |
| `VDD` | 5 V or 3.3 V, depending on your LCD module |
| `VO` / `V0` | Contrast potentiometer wiper |
| `RS` | STM32 `PB0` |
| `RW` | Ground |
| `E` / `EN` | STM32 `PB1` |
| `D0` | Not connected |
| `D1` | Not connected |
| `D2` | Not connected |
| `D3` | Not connected |
| `D4` | STM32 `PB4` |
| `D5` | STM32 `PB5` |
| `D6` | STM32 `PB6` |
| `D7` | STM32 `PB7` |
| `A` / `LED+` | Backlight supply through a resistor if the module does not include one |
| `K` / `LED-` | Ground |

Tie LCD `RW` to ground because the driver only writes to the display. If the LCD is powered from 5 V, confirm that its input-high threshold accepts 3.3 V logic from the STM32, or use a level shifter.

### DC Fan Driver

Do not connect the fan directly to an STM32 GPIO pin. Use a transistor or logic-level N-MOSFET driver stage.

| Driver Node | Connect To |
| --- | --- |
| STM32 PWM output | `PA6` / `TIM3_CH1` |
| MOSFET gate or transistor base | PWM input through a suitable resistor |
| Fan positive terminal | External fan supply positive |
| Fan negative terminal | MOSFET drain or transistor collector |
| MOSFET source or transistor emitter | Ground |
| Flyback diode | Across the fan terminals, reverse-biased during normal operation |
| External fan supply ground | Common ground with STM32 |

The configured PWM frequency is 20 kHz.

### Alarm LED

| LED Connection | Connect To |
| --- | --- |
| LED anode | STM32 `PA5` through a current-limiting resistor |
| LED cathode | Ground |

The default firmware treats the alarm LED as active-high. Change `ALARM_LED_ACTIVE_HIGH` in `include/app/project_config.h` if your LED is wired active-low.

## Temperature Behavior

The LM35 conversion uses fixed-point integer math:

`temperature_tenths_c = ADC_raw * Vref_mV / 4095`

With `Vref = 3300 mV`, this works because LM35 outputs `10 mV / deg C`, so millivolts equal tenths of a degree C.

| Temperature | Fan Duty |
| --- | --- |
| T < 25 C | 0% |
| 25 C <= T < 30 C | 33% |
| 30 C <= T < 35 C | 66% |
| T >= 35 C | 100% |
| T >= 40 C | OVERHEAT, 100%, alarm LED on |

## Layer Structure

```text
include/, src/
  mcal/   RCC, GPIO, NVIC, SysTick/DWT delay, DMA2 Stream0, ADC1, TIM3 PWM
  hal/    LM35, LCD1602, DC fan, alarm LED
  app/    Mealy state machine and application loop
```

ADC1 runs in continuous conversion mode with DMA2 Stream0 in circular mode. The application receives temperature samples through an interrupt path; it does not poll ADC conversion flags.

## Build

The preset uses the tool locations supplied for this machine:

```powershell
& 'C:\Users\amkma\Downloads\Programs\cmake-4.3.0-rc1-windows-x86_64\bin\cmake.exe' --preset arm-gcc-ninja
& 'C:\Users\amkma\Downloads\Programs\cmake-4.3.0-rc1-windows-x86_64\bin\cmake.exe' --build --preset arm-gcc-ninja
```

Build outputs:

```text
build/auto_cooler.elf
build/auto_cooler.hex
build/auto_cooler.bin
```

## Notes

- Default clock is the STM32F401 reset HSI clock at 16 MHz.
- PWM frequency is configured to 20 kHz.
- The linker script is build support under `cmake/linker/`; drivers and application code stay in `.c`/`.h` files.
- If your exact board wiring differs, update only `include/app/project_config.h`.
- The assignment asks for realistic incremental commits. This workspace started empty, so do not fabricate old timestamps; make real commits as you test and explain the project.
