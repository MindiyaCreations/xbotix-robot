#include "vl53l0x_platform.h"
#include "vl53l0x_api.h"

// 1. Write Function
VL53L0X_Error VL53L0X_WriteMulti(VL53L0X_DEV Dev, uint8_t index, uint8_t *pdata, uint32_t count) {
    HAL_StatusTypeDef status = HAL_I2C_Mem_Write(
        (I2C_HandleTypeDef*)Dev->I2cHandle,
        Dev->I2cDevAddr,
        index,
        I2C_MEMADD_SIZE_8BIT,
        pdata,
        count,
        100
    );
    return (status == HAL_OK) ? VL53L0X_ERROR_NONE : VL53L0X_ERROR_CONTROL_INTERFACE;
}

// 2. Read Function
VL53L0X_Error VL53L0X_ReadMulti(VL53L0X_DEV Dev, uint8_t index, uint8_t *pdata, uint32_t count) {
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
        (I2C_HandleTypeDef*)Dev->I2cHandle,
        Dev->I2cDevAddr,
        index,
        I2C_MEMADD_SIZE_8BIT,
        pdata,
        count,
        100
    );
    return (status == HAL_OK) ? VL53L0X_ERROR_NONE : VL53L0X_ERROR_CONTROL_INTERFACE;
}

// 3. Single Byte Wrappers (Required)
VL53L0X_Error VL53L0X_WrByte(VL53L0X_DEV Dev, uint8_t index, uint8_t data) {
    return VL53L0X_WriteMulti(Dev, index, &data, 1);
}

VL53L0X_Error VL53L0X_WrWord(VL53L0X_DEV Dev, uint8_t index, uint16_t data) {
    uint8_t buff[2];
    buff[0] = data >> 8;
    buff[1] = data & 0xFF;
    return VL53L0X_WriteMulti(Dev, index, buff, 2);
}

VL53L0X_Error VL53L0X_WrDWord(VL53L0X_DEV Dev, uint8_t index, uint32_t data) {
    uint8_t buff[4];
    buff[0] = (data >> 24) & 0xFF;
    buff[1] = (data >> 16) & 0xFF;
    buff[2] = (data >> 8) & 0xFF;
    buff[3] = data & 0xFF;
    return VL53L0X_WriteMulti(Dev, index, buff, 4);
}

VL53L0X_Error VL53L0X_RdByte(VL53L0X_DEV Dev, uint8_t index, uint8_t *data) {
    return VL53L0X_ReadMulti(Dev, index, data, 1);
}

VL53L0X_Error VL53L0X_RdWord(VL53L0X_DEV Dev, uint8_t index, uint16_t *data) {
    uint8_t buff[2];
    VL53L0X_Error status = VL53L0X_ReadMulti(Dev, index, buff, 2);
    *data = (buff[0] << 8) | buff[1];
    return status;
}

VL53L0X_Error VL53L0X_RdDWord(VL53L0X_DEV Dev, uint8_t index, uint32_t *data) {
    uint8_t buff[4];
    VL53L0X_Error status = VL53L0X_ReadMulti(Dev, index, buff, 4);
    *data = (buff[0] << 24) | (buff[1] << 16) | (buff[2] << 8) | buff[3];
    return status;
}

// --- Add these to vl53l0x_platform.c ---

// 1. Polling Delay (Required for waiting loops)
VL53L0X_Error VL53L0X_PollingDelay(VL53L0X_DEV Dev) {
    VL53L0X_Error status = VL53L0X_ERROR_NONE;

    // A simple 1ms delay is standard for polling
    HAL_Delay(1);

    return status;
}

// 2. Update Byte (Read-Modify-Write wrapper)
// This reads a byte, applies an AND mask, applies an OR mask, and writes it back.
VL53L0X_Error VL53L0X_UpdateByte(VL53L0X_DEV Dev, uint8_t index, uint8_t AndData, uint8_t OrData) {
    VL53L0X_Error Status = VL53L0X_ERROR_NONE;
    uint8_t data;

    // Read the current data
    Status = VL53L0X_RdByte(Dev, index, &data);
    if (Status != VL53L0X_ERROR_NONE) {
        return Status;
    }

    // Apply the masks
    data = (data & AndData) | OrData;

    // Write it back
    Status = VL53L0X_WrByte(Dev, index, data);

    return Status;
}
