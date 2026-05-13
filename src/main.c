#include "DEV_Config.h"
#include "LCD_1in28.h"
#include "QMI8658.h"
#include <math.h>

#define SCREEN_SIZE 240

#define CSWAP(col) ((col<<8)&0xff00)|(col>>8)

void draw_horizon(float pitch, float roll) {
    int cx = SCREEN_SIZE / 2;
    int cy = SCREEN_SIZE / 2;
    
    float sin_roll = sinf(roll * 0.0174533f);
    float cos_roll = cosf(roll * 0.0174533f);
    int pitch_offset = (int)(pitch * 2);
    
    uint16_t *image = (uint16_t *)malloc(SCREEN_SIZE * SCREEN_SIZE * 2);
    
    for (int y = 0; y < SCREEN_SIZE; y++) {
        for (int x = 0; x < SCREEN_SIZE; x++) {
            int dx = x - cx;
            int dy = y - cy;
            
            // Rotate point around center
            float rot_y = -dx * sin_roll + dy * cos_roll;
            
            // Sky above horizon, ground below
            uint16_t color = (rot_y < pitch_offset) ? BLUE : BROWN;
            
            // Horizon line
            if (abs((int)rot_y - pitch_offset) < 2) color = WHITE;
            
            // Aircraft reference (white horizontal line at screen center)
            if (abs(dy) < 2 && abs(dx) < 40) color = YELLOW;
            if (abs(dy) < 2 && (abs(dx) >= 40 && abs(dx) < 45)) color = WHITE;
            
            // Roll marks at center
            if (abs(dx) < 2 && dy < -50 && dy > -60) color = WHITE;
            
            image[x + SCREEN_SIZE * y] = CSWAP(color);
        }
    }
    
    LCD_1IN28_Display_Fast(image);
    free(image);
}

int main(void) {
    if (DEV_Module_Init() != 0) {
        return -1;
    }
    
    LCD_1IN28_Init(VERTICAL);
    LCD_1IN28_Clear(BLACK);
    DEV_SET_PWM(100);
    
    QMI8658_init();
    
    float acc[3], gyro[3];
    unsigned int tim_count = 0;
    
    float pitch = 0.0f, roll = 0.0f;
    float dt = 0.02f;
    
    while (1) {
        QMI8658_read_xyz(acc, gyro, &tim_count);
        
        int x=0, y=1, z=2;
        float accel_pitch = atan2f(acc[z], -acc[x]) * 57.2958f;
        float accel_roll = - (atan2f(acc[x], acc[y]) * 57.2958f + 90.0f);
        
        // // Adaptive filter: use gyro magnitude to adjust blend
        // float gyro_mag = sqrtf(gyro[0]*gyro[0] + gyro[1]*gyro[1]);
        // float alpha = (gyro_mag > 10.0f) ? 0.98f : 0.85f;
        
        // pitch = alpha * (pitch + gyro[1] * dt) + (1.0f - alpha) * accel_pitch;
        // roll = alpha * (roll + gyro[0] * dt) + (1.0f - alpha) * accel_roll;
        
        draw_horizon(accel_pitch, accel_roll);      
        DEV_Delay_ms(20);
    }
    
    return 0;
}
