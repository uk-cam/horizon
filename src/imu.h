#ifndef IMU_H
#define IMU_H

#include <stdint.h>

typedef struct {
    float accel_x, accel_y, accel_z;
    float gyro_x, gyro_y, gyro_z;
} imu_data_t;

void imu_init(void);
imu_data_t imu_read(void);

#endif
