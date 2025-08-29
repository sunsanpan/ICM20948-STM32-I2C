#ifndef INC_ICM20948_H_
#define INC_ICM20948_H_

#include "stm32f4xx_hal.h"

// Define the two possible I2C addresses for the ICM-20948
#define ICM_ADDR_AD0_LOW  (0x68 << 1) // 0xD0
#define ICM_ADDR_AD0_HIGH (0x69 << 1) // 0xD2

// ICM-20948 registers used for this example
#define REG_WHO_AM_I      0x00
#define REG_PWR_MGMT_1    0x06
#define REG_ACCEL_XOUT_H  0x2D
#define REG_GYRO_XOUT_H   0x33
#define REG_REG_BANK_SEL  0x7F

// Structure to hold 3-axis sensor data in m/s^2
typedef struct {
    float x;
    float y;
    float z;
} ICM_3AXIS_DATA_M_S2;

// Structure to hold 3-axis sensor data in deg/s
typedef struct {
    float x;
    float y;
    float z;
} ICM_3AXIS_DATA_DPS;

/**
 * @brief Initialize the ICM-20948 sensor for Accel/Gyro data.
 *
 * @param hi2c Pointer to the I2C peripheral handle.
 * @return HAL_StatusTypeDef HAL_OK on success, HAL_ERROR on failure.
 */
HAL_StatusTypeDef icm20948_init_accel_gyro(I2C_HandleTypeDef *hi2c);

/**
 * @brief Reads accelerometer data and converts it to m/s^2.
 *
 * @param hi2c Pointer to the I2C peripheral handle.
 * @param data Pointer to a structure to store the accelerometer data.
 * @return HAL_StatusTypeDef HAL_OK on success, HAL_ERROR on failure.
 */
HAL_StatusTypeDef icm20948_read_accel_m_s2(I2C_HandleTypeDef *hi2c, ICM_3AXIS_DATA_M_S2 *data);

/**
 * @brief Reads gyroscope data and converts it to deg/s.
 *
 * @param hi2c Pointer to the I2C peripheral handle.
 * @param data Pointer to a structure to store the gyroscope data.
 * @return HAL_StatusTypeDef HAL_OK on success, HAL_ERROR on failure.
 */
HAL_StatusTypeDef icm20948_read_gyro_dps(I2C_HandleTypeDef *hi2c, ICM_3AXIS_DATA_DPS *data);

#endif /* INC_ICM20948_H_ */
