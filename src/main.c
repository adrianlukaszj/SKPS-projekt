#include <unistd.h>				//Needed for I2C port
#include <fcntl.h>				//Needed for I2C port
#include <sys/ioctl.h>			//Needed for I2C port
#include <linux/i2c-dev.h>		//Needed for I2C port
#include <stdint.h>
#include <stdio.h>
#include "lcd.h"

#define I2C_DEVICE "/dev/i2c-1"
#define I2C_ADC_ADDR 0x6e
#define I2C_LCD_ADDR 0x27

int read_adc(int fd, int channel);
void display_data_lcd(int fd, const char* value);

int main() {
    int adc_fd = open(I2C_DEVICE, O_RDWR);
    int lcd_fd = open(I2C_DEVICE, O_RDWR);

    if (adc_fd < 0 || lcd_fd < 0) {
        printf("Failed to open the i2c bus\n");
		return -1;
    }
    printf("Opened the i2c bus\n");

    if (ioctl(adc_fd, I2C_SLAVE, I2C_ADC_ADDR) < 0) {
        printf("Failed to acquire bus access and/or talk to slave.\n");
		return -1;
    }
    printf("Connected to ADC\n");

    if (ioctl(lcd_fd, I2C_SLAVE, I2C_LCD_ADDR) < 0) {
        printf("Failed to acquire bus access and/or talk to slave.\n");
		return -1;
    }
    printf("Connected to LCD\n");

    lcd_init(lcd_fd);

    while (1) {
        int ch1 = read_adc(adc_fd, 1);
        printf("Channel 1: %d\n", ch1);
        if (ch1 == -1) {
            printf("Error reading channel 1");
            return -1;
        }
        
        int ch2 = read_adc(adc_fd, 2);
        printf("Channel 2: %d\n", ch2);
        if (ch2 == -1) {
            printf("Error reading channel 2");
            return -1;
        }

        char line1[17], line2[17];
        snprintf(line1, sizeof(line1), "Ch1: %d", ch1);
        snprintf(line2, sizeof(line2), "Ch2: %d", ch2);

        lcd_send_cmd(lcd_fd, 0x01); // clear display
        usleep(2000);               // wait for clear

        lcd_set_cursor(lcd_fd, 0, 0);
        display_data_lcd(lcd_fd, line1);

        lcd_set_cursor(lcd_fd, 1, 0);
        display_data_lcd(lcd_fd, line2);

        usleep(2000);
    }
}

int read_adc(int fd, int channel) {
    uint8_t config = channel == 1 ? 0b10011000 : 0b10111000;  // One-shot, channel 1/2, 16-bit, gain x1

    if (write(fd, &config, 1) != 1) {
        perror("Failed to write config to ADC");
        return -1;
    } else {
        printf("Config written to ADC\n");
    }

    uint8_t buffer[3];
    int retries = 20;  // ~20 * 5ms = 100ms max wait

    while (retries--) {
        usleep(5000);  // wait 5 ms

        if (read(fd, buffer, 3) != 3) {
            printf("Failed to read from ADC.\n");
            return -1;
        }

        if (!(buffer[2] & 0x80)) {  // ready bit cleared
            int16_t raw = (buffer[0] << 8) | buffer[1];
            return raw;
        }
    }

    printf("ADC conversion timed out.\n");
    return -1;
}

void display_data_lcd(int fd, const char* value) {
    while (*value) {
        lcd_send_data(fd, *value++);
    }
}