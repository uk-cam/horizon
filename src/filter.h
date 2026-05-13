#ifndef FILTER_H
#define FILTER_H

#include "imu.h"

typedef struct {
    float pitch;  // degrees
    float roll;   // degrees
} attitude_t;

void filter_init(void);
attitude_t filter_update(imu_data_t data);

#endif
