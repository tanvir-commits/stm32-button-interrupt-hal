# STM32 Button Interrupt - HAL Only Implementation

A clean, HAL-only implementation of button interrupts for STM32C0xx microcontrollers. This project demonstrates button handling with hardware debouncing assumption, using only STM32 HAL libraries (no BSP).

## Features

- **HAL-only**: No Board Support Package (BSP) dependencies
- **Button Handler Module**: Clean, modular button handling code
- **Hardware Debouncing**: Assumes hardware debouncing is implemented
- **UART Debug Output**: Button press counts via UART2 (printf redirection)
- **Two Buttons**: UP (PA0) and DOWN (PA1) buttons with counter reset logic

## Hardware Setup

- **MCU**: STM32C031C6Tx (or compatible STM32C0xx)
- **UP Button**: PA0 (EXTI0) - Pull-up, falling edge trigger
- **DOWN Button**: PA1 (EXTI1) - Pull-up, falling edge trigger
- **LED**: PA5 (optional, for blink speed control)
- **UART**: USART2 (for debug output via ST-Link VCP)

## Project Structure

```
Button_Interrupt_HAL/
├── Core/
│   ├── Inc/
│   │   ├── main.h
│   │   ├── button_handler.h      # Button handler API
│   │   └── stm32c0xx_it.h
│   └── Src/
│       ├── main.c                 # Main application
│       ├── button_handler.c       # Button handler implementation
│       └── stm32c0xx_it.c        # Interrupt handlers
├── Drivers/                       # HAL drivers and CMSIS
├── Button_Interrupt_HAL.ioc       # STM32CubeMX configuration
└── README.md
```

## Key Implementation Details

### Button Handler Module

The `button_handler` module provides a simple, clean interface for button handling:

- **ButtonHandler_Init()**: Initialize button counters
- **ButtonHandler_Process()**: Process button events (empty - hardware debouncing)
- **ButtonHandler_OnInterrupt()**: Handle button interrupt from ISR

### Interrupt Configuration

- **EXTI0_1_IRQHandler**: Handles interrupts from PA0 and PA1
- **Falling Edge Trigger**: Buttons are active-low (pull-up configuration)
- **Counter Logic**: Pressing UP increments UP counter and resets DOWN counter (and vice versa)

### UART Output

Button press counts are output via UART2 using `printf` redirection:

```
UP count=1
UP count=2
DOWN count=1
DOWN count=2
```

### Hardware Debouncing

This implementation assumes hardware debouncing (RC circuit or debounce IC). The software does not implement debouncing logic, keeping the code simple and fast.

## Configuration

### STM32CubeMX Setup

1. Select MCU: STM32C031C6Tx (or your STM32C0xx MCU)
2. Configure GPIO:
   - PA0: GPIO_EXTI, Falling edge, Pull-up
   - PA1: GPIO_EXTI, Falling edge, Pull-up
   - PA5: GPIO_Output (for LED, optional)
3. Configure USART2:
   - Mode: Asynchronous
   - Baud Rate: 115200
   - Enable USART2 global interrupt (optional)
4. Configure NVIC:
   - Enable EXTI0_1_IRQn

### Pin Mapping

| Function | Pin | EXTI Line | Handler |
|----------|-----|-----------|---------|
| UP Button | PA0 | EXTI0 | EXTI0_1_IRQHandler |
| DOWN Button | PA1 | EXTI1 | EXTI0_1_IRQHandler |
| LED | PA5 | - | - |
| UART2 TX | PA2 | - | - |
| UART2 RX | PA3 | - | - |

## Usage

1. Open `Button_Interrupt_HAL.ioc` in STM32CubeMX
2. Configure pins and peripherals as described above
3. Generate code
4. Build and flash to your STM32 board
5. Connect to UART2 via ST-Link VCP (115200 baud)
6. Press buttons and observe count output

## Changing Button Pins

To change button pins:

1. **In STM32CubeMX (.ioc file)**:
   - Remove EXTI configuration from old pins
   - Configure new pins as GPIO_EXTI with falling edge and pull-up
   - Update NVIC to enable the appropriate EXTI interrupt:
     - Pins 0-1 → `EXTI0_1_IRQn`
     - Pins 2-3 → `EXTI2_3_IRQn`
     - Pins 4-15 → `EXTI4_15_IRQn`
   - Regenerate code

2. **In C code**:
   - The pin definitions in `main.h` are auto-generated (no changes needed)
   - If pins move to a different EXTI line, update `stm32c0xx_it.c`:
     - Change the interrupt handler name (e.g., `EXTI0_1_IRQHandler` → `EXTI4_15_IRQHandler`)
     - Update the handler to call `HAL_GPIO_EXTI_IRQHandler` for the new pins

## Differences from BSP Version

This HAL-only version:
- ✅ No BSP dependencies
- ✅ Direct HAL GPIO calls
- ✅ Cleaner, more portable code
- ✅ Easier to adapt to custom hardware
- ❌ No BSP convenience functions (LED, button helpers)

## Documentation

For EXTI line mapping and interrupt handler information, refer to:
- **STM32C0xx Reference Manual** (RM0490 or similar)
- Section: "External interrupt/event controller (EXTI)"
- EXTI line number = GPIO pin number (PA0 → EXTI0, PA1 → EXTI1, etc.)

## License

This project uses STM32 HAL drivers which are licensed under BSD-3-Clause. See `Drivers/STM32C0xx_HAL_Driver/LICENSE.txt` for details.

## Author

Created for STM32C0xx HAL-only button interrupt demonstration.

