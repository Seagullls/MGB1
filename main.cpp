/* mbed Microcontroller Library
 * Copyright (c) 2019 ARM Limited
 * SPDX-License-Identifier: Apache-2.0
 */
#include "mbed.h"
#include "Adafruit_SSD1306.h"
#include "BME280_SPI.h"
#include "utils.h"

DigitalOut myled(LED1);
DigitalOut myled2(LED2);


I2CPreInit gI2C(D14,D15);
Adafruit_SSD1306_I2c gOled2(gI2C,D0);
//   BME280_SPI(PinName mosi, PinName miso, PinName sclk, PinName cs);
//BME280_SPI sensor(D12, D11, D13, D9); // miso, mosi, sclk, cs
BME280_SPI sensor(D11, D12, D13, D8); // miso, mosi, sclk, cs
int main()
{   uint16_t x=0;

    //gOled1.printf("%ux%u OLED Display\r\n", gOled1.width(), gOled1.height());
    
    gOled2.begin();
    //gOled2.enable_output(true);
    thread_sleep_for(100);
    gOled2.clearDisplay();
    thread_sleep_for(100);
    gOled2.printf("%ux%u OLED Display\r\n", gOled2.width(), gOled2.height());
    gOled2.display();
    
    sensor.initialize();
    char text[64];
    while(1)
    {
        myled = !myled;
        myled2 = !myled;
        //gOled1.printf("%u\r",x);
        //gOled1.display();
        //gOled2.display();
        sprintf(text, "Temp: %3.2f           Pres: %04.2f           Count:%u", sensor.getTemperature(), sensor.getPressure(), x);
        printf("%s\n", text);
        
        gOled2.setTextCursor(1,1);
        gOled2.clearDisplay();
        thread_sleep_for(100);
        //gOled2.setTextCursor(1,1);
        gOled2.printf("%s",text);
        gOled2.display();
        x++;
        thread_sleep_for(1000);
        printf("%u\n", x);
    }
}


