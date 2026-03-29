#pragma once

// AI-Thinker ESP32-CAM pin definitions for OV2640
// Change these if using a different ESP32-CAM module

#define CAM_PIN_PWDN    32   // Power down - active high
#define CAM_PIN_RESET   -1   // Not wired on AI-Thinker, use software reset
#define CAM_PIN_XCLK     0   // External clock (NOTE: also boot mode pin - remove IO0 jumper after flash)
#define CAM_PIN_SIOD    26   // SCCB SDA
#define CAM_PIN_SIOC    27   // SCCB SCL

// Data bus D0-D7
#define CAM_PIN_D7      35
#define CAM_PIN_D6      34
#define CAM_PIN_D5      39
#define CAM_PIN_D4      36
#define CAM_PIN_D3      21
#define CAM_PIN_D2      19
#define CAM_PIN_D1      18
#define CAM_PIN_D0       5

// Sync signals
#define CAM_PIN_VSYNC   25
#define CAM_PIN_HREF    23
#define CAM_PIN_PCLK    22
