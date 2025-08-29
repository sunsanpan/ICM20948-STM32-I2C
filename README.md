# ICM-20948 Driver for STM32

A lightweight C driver for the ICM-20948 9-axis motion tracking device (3-axis gyroscope, 3-axis accelerometer, and 3-axis magnetometer) designed for STM32 microcontrollers using HAL library.

## Features

- ✅ **Accelerometer support** - Read 3-axis acceleration data in m/s²
- ✅ **Gyroscope support** - Read 3-axis angular velocity data in deg/s
- ✅ **I2C communication** - Uses STM32 HAL I2C functions
- ✅ **Bank switching** - Proper register bank management
- ✅ **Error handling** - Comprehensive error checking and return codes
- ✅ **Unit conversion** - Automatic conversion to standard units
- 🔄 **Magnetometer support** - Not implemented yet

## Hardware Requirements

- STM32 microcontroller (tested with STM32F446RE)
- ICM-20948 sensor module
- I2C connection between STM32 and ICM-20948

## Wiring

Connect your ICM-20948 to the STM32 as follows:

| ICM-20948 Pin | STM32 Pin | Description |
|---------------|-----------|-------------|
| VCC | 3.3V | Power supply |
| GND | GND | Ground |
| SDA | I2C SDA | I2C data line |
| SCL | I2C SCL | I2C clock line |
| AD0 | GND or 3.3V | I2C address select |

### I2C Address Selection

The ICM-20948 I2C address depends on the AD0 pin:
- **AD0 = GND**: Address `0x68` (used by default in this driver)
- **AD0 = 3.3V**: Address `0x69`

## Installation

1. Copy `icm20948.h` and `icm20948.c` to your STM32 project
2. Add the files to your build system
3. Include the header in your main application:

```c
#include "icm20948.h"
```

## Usage

### 1. Initialize I2C

First, configure your I2C peripheral in STM32CubeMX or manually:

```c
I2C_HandleTypeDef hi2c1;
// Configure I2C settings (speed, addressing mode, etc.)
```

### 2. Initialize the Sensor

```c
if (icm20948_init_accel_gyro(&hi2c1) != HAL_OK) {
    // Handle initialization error
    printf("ICM-20948 initialization failed!\n");
}
```

### 3. Read Sensor Data

#### Accelerometer Data

```c
ICM_3AXIS_DATA_M_S2 accel_data;

if (icm20948_read_accel_m_s2(&hi2c1, &accel_data) == HAL_OK) {
    printf("Acceleration -> X: %.2f m/s², Y: %.2f m/s², Z: %.2f m/s²\n", 
           accel_data.x, accel_data.y, accel_data.z);
}
```

#### Gyroscope Data

```c
ICM_3AXIS_DATA_DPS gyro_data;

if (icm20948_read_gyro_dps(&hi2c1, &gyro_data) == HAL_OK) {
    printf("Gyroscope -> X: %.2f deg/s, Y: %.2f deg/s, Z: %.2f deg/s\n", 
           gyro_data.x, gyro_data.y, gyro_data.z);
}
```

### Complete Example

```c
#include "main.h"
#include "icm20948.h"
#include <stdio.h>

I2C_HandleTypeDef hi2c1;

int main(void) {
    HAL_Init();
    SystemClock_Config();
    MX_I2C1_Init();
    MX_USART2_UART_Init(); // For printf output
    
    // Initialize ICM-20948
    if (icm20948_init_accel_gyro(&hi2c1) != HAL_OK) {
        printf("ICM-20948 initialization failed!\n");
        Error_Handler();
    }
    
    printf("ICM-20948 initialized successfully!\n");
    
    ICM_3AXIS_DATA_M_S2 accel_data;
    ICM_3AXIS_DATA_DPS gyro_data;
    
    while (1) {
        // Read accelerometer data
        if (icm20948_read_accel_m_s2(&hi2c1, &accel_data) == HAL_OK) {
            printf("Accel -> X: %.2f, Y: %.2f, Z: %.2f m/s²\n", 
                   accel_data.x, accel_data.y, accel_data.z);
        }
        
        // Read gyroscope data
        if (icm20948_read_gyro_dps(&hi2c1, &gyro_data) == HAL_OK) {
            printf("Gyro  -> X: %.2f, Y: %.2f, Z: %.2f deg/s\n", 
                   gyro_data.x, gyro_data.y, gyro_data.z);
        }
        
        HAL_Delay(100); // Read every 100ms
    }
}
```

## API Reference

### Initialization

#### `icm20948_init_accel_gyro()`

```c
HAL_StatusTypeDef icm20948_init_accel_gyro(I2C_HandleTypeDef *hi2c);
```

Initializes the ICM-20948 sensor for accelerometer and gyroscope operation.

**Parameters:**
- `hi2c`: Pointer to I2C handle

**Returns:**
- `HAL_OK`: Initialization successful
- `HAL_ERROR`: Initialization failed

**What it does:**
- Verifies sensor identity (WHO_AM_I register)
- Performs soft reset
- Configures clock source to PLL
- Wakes up the device

### Data Reading

#### `icm20948_read_accel_m_s2()`

```c
HAL_StatusTypeDef icm20948_read_accel_m_s2(I2C_HandleTypeDef *hi2c, ICM_3AXIS_DATA_M_S2 *data);
```

Reads accelerometer data and converts to m/s².

**Parameters:**
- `hi2c`: Pointer to I2C handle
- `data`: Pointer to store accelerometer data

**Returns:**
- `HAL_OK`: Read successful
- `HAL_ERROR`: Read failed

#### `icm20948_read_gyro_dps()`

```c
HAL_StatusTypeDef icm20948_read_gyro_dps(I2C_HandleTypeDef *hi2c, ICM_3AXIS_DATA_DPS *data);
```

Reads gyroscope data and converts to degrees per second.

**Parameters:**
- `hi2c`: Pointer to I2C handle
- `data`: Pointer to store gyroscope data

**Returns:**
- `HAL_OK`: Read successful
- `HAL_ERROR`: Read failed

## Data Structures

### `ICM_3AXIS_DATA_M_S2`

Structure for accelerometer data in m/s²:

```c
typedef struct {
    float x;  // X-axis acceleration
    float y;  // Y-axis acceleration  
    float z;  // Z-axis acceleration
} ICM_3AXIS_DATA_M_S2;
```

### `ICM_3AXIS_DATA_DPS`

Structure for gyroscope data in degrees per second:

```c
typedef struct {
    float x;  // X-axis angular velocity
    float y;  // Y-axis angular velocity
    float z;  // Z-axis angular velocity
} ICM_3AXIS_DATA_DPS;
```

## Configuration Details

### Current Settings

- **Accelerometer Full-Scale Range**: ±2g
- **Accelerometer Sensitivity**: 16,384 LSB/g
- **Gyroscope Full-Scale Range**: ±250 dps
- **Gyroscope Sensitivity**: 131 LSB/(deg/s)
- **Clock Source**: PLL (most stable)

### Customization

To modify the sensor ranges, update the sensitivity constants in `icm20948.c`:

```c
// For different accelerometer ranges:
// ±2g:  16384 LSB/g
// ±4g:  8192 LSB/g  
// ±8g:  4096 LSB/g
// ±16g: 2048 LSB/g
#define ACCEL_SENSITIVITY_2G 16384.0f

// For different gyroscope ranges:
// ±250 dps:  131 LSB/(deg/s)
// ±500 dps:  65.5 LSB/(deg/s)
// ±1000 dps: 32.8 LSB/(deg/s)
// ±2000 dps: 16.4 LSB/(deg/s)
#define GYRO_SENSITIVITY_250DPS 131.0f
```

## Troubleshooting

### Common Issues

1. **Initialization fails with HAL_ERROR**
   - Check I2C wiring (SDA, SCL, power, ground)
   - Verify I2C address (AD0 pin state)
   - Ensure I2C is properly configured in STM32CubeMX
   - Check pull-up resistors on I2C lines (typically 4.7kΩ)

2. **Data reads return HAL_ERROR**
   - Sensor may not be properly initialized
   - I2C communication issues
   - Check sensor power supply (3.3V)

3. **Incorrect data readings**
   - Verify sensor orientation
   - Check unit conversions
   - Ensure proper delays after initialization

### Debug Tips

- Use an oscilloscope or logic analyzer to verify I2C communication
- Check WHO_AM_I register manually (should return 0xEA)
- Enable I2C error interrupts for better debugging
- Verify sensor power consumption (should be ~3.2mA in normal mode)

## Testing

This driver has been tested with:
- **MCU**: STM32F446RE
- **Development Board**: NUCLEO-F446RE
- **IDE**: STM32CubeIDE
- **HAL Version**: STM32Cube_FW_F4_V1.27.1

## Future Enhancements

- [ ] Magnetometer support
- [ ] FIFO buffer operations
- [ ] Interrupt handling
- [ ] Low-power modes
- [ ] Temperature sensor reading
- [ ] Configurable full-scale ranges
- [ ] DMP (Digital Motion Processor) support
- [ ] SPI communication support

## License

This driver is provided as-is for educational and commercial use. Feel free to modify and distribute according to your project needs.

## Contributing

Contributions are welcome! Please feel free to submit issues, feature requests, or pull requests.

---

**Author**: Sunny Pandey
**Version**: 1.0  
**Last Updated**: August 2025