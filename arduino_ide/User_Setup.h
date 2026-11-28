// Replace  Arduino/libraries/TFT_eSPI/User_Setup.h  with this file
// (ESP32-C3 Super Mini + 1.8" ST7735 128x160)
#include <sdkconfig.h>
#if CONFIG_IDF_TARGET_ESP32C3
#include <soc/soc.h>
#undef REG_SPI_BASE
#define REG_SPI_BASE(i) DR_REG_SPI2_BASE
#endif

#define ST7735_DRIVER
#define TFT_WIDTH  128
#define TFT_HEIGHT 160
#define ST7735_GREENTAB     // try ST7735_REDTAB / ST7735_BLACKTAB if the picture is shifted or colours are wrong

#define TFT_MOSI 6
#define TFT_SCLK 4
#define TFT_CS   7
#define TFT_DC   3
#define TFT_RST  10
#define TFT_MISO -1

#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define SPI_FREQUENCY 1000000
