#include "icm20948.h"

// Constants for conversion
#define GRAVITY 9.80665f // m/s^2
// Sensitivity for +/- 2g FSR (Full-Scale Range)
#define ACCEL_SENSITIVITY_2G 16384.0f // LSB/g
// Sensitivity for +/- 250 dps FSR (Full-Scale Range)
#define GYRO_SENSITIVITY_250DPS 131.0f // LSB/(dps)

// Private function to set a register bank
static HAL_StatusTypeDef icm_set_bank(I2C_HandleTypeDef *hi2c, uint8_t bank);

/**
 * @brief Initialize the ICM-20948 sensor for Accel/Gyro data.
 *
 * @param hi2c Pointer to the I2C peripheral handle.
 * @return HAL_StatusTypeDef HAL_OK on success, HAL_ERROR on failure.
 */
HAL_StatusTypeDef icm20948_init_accel_gyro(I2C_HandleTypeDef *hi2c) {
    uint8_t rx_data = 0;

    // 1. Verify WHO_AM_I register (in bank 0)
    // The device must be in bank 0 by default on startup.
    if (HAL_I2C_Mem_Read(hi2c, ICM_ADDR_AD0_LOW, REG_WHO_AM_I, 1, &rx_data, 1, 100) != HAL_OK) {
        return HAL_ERROR;
    }
    // Correct WHO_AM_I value is 0xEA
    if (rx_data != 0xEA) {
        return HAL_ERROR;
    }

    // 2. Perform a soft reset on the device
    uint8_t tx_data = 0x80;
    if (HAL_I2C_Mem_Write(hi2c, ICM_ADDR_AD0_LOW, REG_PWR_MGMT_1, 1, &tx_data, 1, 100) != HAL_OK) {
        return HAL_ERROR;
    }
    // Wait for the reset to complete
    HAL_Delay(100);

    // 3. Wake up the device and set the clock source to PLL
    tx_data = 0x01; // `0x01` selects PLL
    if (HAL_I2C_Mem_Write(hi2c, ICM_ADDR_AD0_LOW, REG_PWR_MGMT_1, 1, &tx_data, 1, 100) != HAL_OK) {
        return HAL_ERROR;
    }
    // Wait for the PLL to stabilize
    HAL_Delay(100);

    return HAL_OK;
}

/**
 * @brief Reads accelerometer data and converts it to m/s^2.
 *
 * @param hi2c Pointer to the I2C peripheral handle.
 * @param data Pointer to a structure to store the accelerometer data.
 * @return HAL_StatusTypeDef HAL_OK on success, HAL_ERROR on failure.
 */
HAL_StatusTypeDef icm20948_read_accel_m_s2(I2C_HandleTypeDef *hi2c, ICM_3AXIS_DATA_M_S2 *data) {
    uint8_t accel_bytes[6];
    int16_t raw_x, raw_y, raw_z;

    // Set bank 0 to access sensor data registers
    if (icm_set_bank(hi2c, 0) != HAL_OK) return HAL_ERROR;

    if (HAL_I2C_Mem_Read(hi2c, ICM_ADDR_AD0_LOW, REG_ACCEL_XOUT_H, 1, accel_bytes, 6, 100) != HAL_OK) {
        return HAL_ERROR;
    }

    // Combine high and low bytes into signed 16-bit integers
    raw_x = (int16_t)((accel_bytes[0] << 8) | accel_bytes[1]);
    raw_y = (int16_t)((accel_bytes[2] << 8) | accel_bytes[3]);
    raw_z = (int16_t)((accel_bytes[4] << 8) | accel_bytes[5]);

    // Convert raw LSB data to m/s^2
    data->x = ((float)raw_x / ACCEL_SENSITIVITY_2G) * GRAVITY;
    data->y = ((float)raw_y / ACCEL_SENSITIVITY_2G) * GRAVITY;
    data->z = ((float)raw_z / ACCEL_SENSITIVITY_2G) * GRAVITY;

    return HAL_OK;
}

/**
 * @brief Reads gyroscope data and converts it to deg/s.
 *
 * @param hi2c Pointer to the I2C peripheral handle.
 * @param data Pointer to a structure to store the gyroscope data.
 * @return HAL_StatusTypeDef HAL_OK on success, HAL_ERROR on failure.
 */
HAL_StatusTypeDef icm20948_read_gyro_dps(I2C_HandleTypeDef *hi2c, ICM_3AXIS_DATA_DPS *data) {
    uint8_t gyro_bytes[6];
    int16_t raw_x, raw_y, raw_z;

    // Set bank 0 to access sensor data registers
    if (icm_set_bank(hi2c, 0) != HAL_OK) return HAL_ERROR;

    if (HAL_I2C_Mem_Read(hi2c, ICM_ADDR_AD0_LOW, REG_GYRO_XOUT_H, 1, gyro_bytes, 6, 100) != HAL_OK) {
        return HAL_ERROR;
    }

    // Combine high and low bytes into signed 16-bit integers
    raw_x = (int16_t)((gyro_bytes[0] << 8) | gyro_bytes[1]);
    raw_y = (int16_t)((gyro_bytes[2] << 8) | gyro_bytes[3]);
    raw_z = (int16_t)((gyro_bytes[4] << 8) | gyro_bytes[5]);

    // Convert raw LSB data to deg/s
    data->x = (float)raw_x / GYRO_SENSITIVITY_250DPS;
    data->y = (float)raw_y / GYRO_SENSITIVITY_250DPS;
    data->z = (float)raw_z / GYRO_SENSITIVITY_250DPS;

    return HAL_OK;
}

/**
 * @brief Helper function to set the register bank.
 *
 * @param hi2c Pointer to the I2C peripheral handle.
 * @param bank The bank number (0, 1, 2, or 3).
 * @return HAL_StatusTypeDef HAL_OK on success, HAL_ERROR on failure.
 */
static HAL_StatusTypeDef icm_set_bank(I2C_HandleTypeDef *hi2c, uint8_t bank) {
    uint8_t tx_data = (bank << 4);
    return HAL_I2C_Mem_Write(hi2c, ICM_ADDR_AD0_LOW, REG_REG_BANK_SEL, 1, &tx_data, 1, 100);
}
