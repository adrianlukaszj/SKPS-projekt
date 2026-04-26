#include <stdint.h>
#include <unistd.h>

#include "lcd.h"

#define LCD_BACKLIGHT 0b00001000
#define LCD_ENABLE 0b00000100
#define LCD_COMMAND 0
#define LCD_DATA 1

void lcd_write_byte(int lcd_fd, uint8_t bits, uint8_t mode) {
    uint8_t high = (bits & 0xF0) | LCD_BACKLIGHT | mode;
    uint8_t low  = ((bits << 4) & 0xF0) | LCD_BACKLIGHT | mode;

    uint8_t data[4] = {
        high | LCD_ENABLE,  // Write high 4 bits
        high,               // Trigger the EN signal
        low | LCD_ENABLE,   // Write low 4 bits
        low                 // Trigger the EN signal
    };
    write(lcd_fd, data, sizeof(data));
    usleep(50);
}

void lcd_send_cmd(int lcd_fd, uint8_t cmd) {
    lcd_write_byte(lcd_fd, cmd, LCD_COMMAND);
}

void lcd_send_data(int lcd_fd, uint8_t data) {
    lcd_write_byte(lcd_fd, data, LCD_DATA);
}

void lcd_init(int lcd_fd) {
    lcd_send_cmd(lcd_fd, 0x33); // init
    lcd_send_cmd(lcd_fd, 0x32); // set to 4-bit mode
    lcd_send_cmd(lcd_fd, 0x06); // cursor move direction
    lcd_send_cmd(lcd_fd, 0x0C); // turn cursor off
    lcd_send_cmd(lcd_fd, 0x28); // 2 line display
    lcd_send_cmd(lcd_fd, 0x01); // clear display
    usleep(2000);
}

void lcd_set_cursor(int lcd_fd, int row, int col) {
    int row_offsets[] = {0x00, 0x40};
    lcd_send_cmd(lcd_fd, 0x80 | (col + row_offsets[row]));
}
