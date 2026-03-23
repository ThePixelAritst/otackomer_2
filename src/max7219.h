#ifndef max7219_h
#define max7219_h
#include <Arduino.h>


class max7219
{
    private:
        const uint8_t data,clk, cs;
        void ssrOut(unsigned char val);
        void pulseCS();
        uint8_t bcdconv(uint8_t cislice);
        void writeMAX7219 (uint8_t address, uint8_t hodnota);
        void init_MAX7219();
        
    public:
        max7219(uint8_t pin_data, uint8_t pin_clk, uint8_t pin_cs);
        void begin();
        void set_brightness(uint16_t brightness);
        void zobraz(int hodnota, uint8_t pozice, uint8_t posun);
        void set_dot();
        void clear_dot();
        
};

#endif