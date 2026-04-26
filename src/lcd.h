#ifndef __LCD_H__
#define __LCD_H__

void lcd_send_cmd(int lcd_fd, uint8_t cmd);

void lcd_send_data(int lcd_fd, uint8_t data);

void lcd_init(int lcd_fd);

void lcd_set_cursor(int lcd_fd, int row, int col);

#endif      // __LCD_H__
