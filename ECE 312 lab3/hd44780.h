/* 
 * File:   hd44780.h
 * Author: jeffj
 *
 * Created on November 21, 2024, 12:33 PM
 */

#ifndef HD44780_H
#define HD44780_H

#include <avr/io.h>
#include <util/delay.h>

// Function Prototypes
void lcd_init(void);
void lcd_cmd(uint8_t cmd);
void lcd_data(char data);
void lcd_print(const char *str);
void lcd_set_cursor(uint8_t row, uint8_t col);

#define LCD_Data_Dir DDRD				/* Define LCD data port direction */
#define LCD_Command_Dir DDRB			/* Define LCD command port direction register */
#define LCD_Data_Port PORTD		/* Define LCD data port */
#define LCD_Command_Port PORTB		/* Define LCD data port */
#define EN PD5							/* Define Enable signal pin */
#define RW PD6							/* Define Read/Write signal pin */
#define RS PD7							/* Define Register Select (data reg./command reg.) signal pin */

void LCD_Command (char);				/* LCD command write function */
void LCD_Char (char);					/* LCD data write function */
void LCD_Init (void);					/* LCD Initialize function */
void LCD_String (char*);				/* Send string to LCD function */
void LCD_String_xy (char,char,char*);	/* Send row, position and string to LCD function */
void LCD_Clear (void);					/* LCD clear function */




#endif // HD44780_H

