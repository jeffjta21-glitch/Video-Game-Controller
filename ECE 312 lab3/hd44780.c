#include "hd44780.h"
#include "defines.h"

// Helper function to send 4 bits to the LCD
static void lcd_send_nibble(uint8_t data) {
    if (data & 0x01) LCD_DATA_PORT |= (1 << LCD_D4);
    else LCD_DATA_PORT &= ~(1 << LCD_D4);

    if (data & 0x02) LCD_DATA_PORT |= (1 << LCD_D5);
    else LCD_DATA_PORT &= ~(1 << LCD_D5);

    if (data & 0x04) LCD_DATA_PORT |= (1 << LCD_D6);
    else LCD_DATA_PORT &= ~(1 << LCD_D6);

    if (data & 0x08) LCD_DATA_PORT |= (1 << LCD_D7);
    else LCD_DATA_PORT &= ~(1 << LCD_D7);

    // Toggle Enable
    LCD_CONTROL_PORT |= (1 << LCD_E);
    _delay_us(1);
    LCD_CONTROL_PORT &= ~(1 << LCD_E);
    _delay_us(100);
}

// Function to send a command to the LCD
void lcd_cmd(uint8_t cmd) {
    LCD_CONTROL_PORT &= ~(1 << LCD_RS); // Command mode
    lcd_send_nibble(cmd >> 4);          // Send higher nibble
    lcd_send_nibble(cmd & 0x0F);        // Send lower nibble
    _delay_ms(2);
}

// Function to send data to the LCD
void lcd_data(char data) {
    LCD_CONTROL_PORT |= (1 << LCD_RS);  // Data mode
    lcd_send_nibble(data >> 4);         // Send higher nibble
    lcd_send_nibble(data & 0x0F);       // Send lower nibble
    _delay_ms(2);
}

// Function to initialize the LCD
void lcd_init(void) {
    LCD_CONTROL_DDR |= (1 << LCD_RS) | (1 << LCD_E);
    LCD_DATA_DDR |= (1 << LCD_D4) | (1 << LCD_D5) | (1 << LCD_D6) | (1 << LCD_D7);

    _delay_ms(20);                      // Wait for LCD to power up
    lcd_cmd(0x03);                      // Initialize in 4-bit mode
    lcd_cmd(0x03);
    lcd_cmd(0x03);
    lcd_cmd(0x02);                      // Set to 4-bit mode

    lcd_cmd(0x28);                      // 2 lines, 5x8 matrix
    lcd_cmd(0x0C);                      // Display ON, Cursor OFF
    lcd_cmd(0x06);                      // Entry mode: Auto-increment
    lcd_cmd(0x01);                      // Clear display
}

// Function to print a string to the LCD
void lcd_print(const char *str) {
    while (*str) {
        lcd_data(*str++);
    }
}

// Function to set the cursor position
void lcd_set_cursor(uint8_t row, uint8_t col) {
    uint8_t pos = (row == 0) ? 0x80 : 0xC0;
    lcd_cmd(pos + col);
}

void LCD_Command (char cmd)							/* LCD command write function */
{
	LCD_Data_Port = cmd;							/* Write command data to LCD data port */
	LCD_Command_Port &= ~((1<<RS)|(1<<RW));			/* Make RS LOW (command reg.), RW LOW (Write) */
	LCD_Command_Port |= (1<<EN);					/* High to Low transition on EN (Enable) */
	_delay_us(1);
	LCD_Command_Port &= ~(1<<EN);
	_delay_ms(3);									/* Wait little bit */
}

void LCD_Char (char char_data)						/* LCD data write function */
{
	LCD_Data_Port = char_data;						/* Write data to LCD data port */
	LCD_Command_Port &= ~(1<<RW);					/* Make RW LOW (Write) */
	LCD_Command_Port |= (1<<EN)|(1<<RS);			/* Make RS HIGH (data reg.) and High to Low transition on EN (Enable) */
	_delay_us(1);
	LCD_Command_Port &= ~(1<<EN);
	_delay_ms(1);									/* Wait little bit */
}

void LCD_Init (void)								/* LCD Initialize function */
{
	LCD_Command_Dir |= (1<<RS)|(1<<RW)|(1<<EN);		/* Make LCD command port direction as o/p */
	LCD_Data_Dir = 0xFF;							/* Make LCD data port direction as o/p */
	
	_delay_ms(20);									/* LCD power up time to get things ready, it should always >15ms */
	LCD_Command (0x38);								/* Initialize 16X2 LCD in 8bit mode */
	LCD_Command (0x0C);								/* Display ON, Cursor OFF command */
	LCD_Command (0x06);								/* Auto Increment cursor */
	LCD_Command (0x01);								/* Clear LCD command */
	LCD_Command (0x80);								/* 8 is for first line and 0 is for 0th position */
}

void LCD_String (char *str)							/* Send string to LCD function */
{
	int i;
	for(i=0;str[i]!=0;i++)							/* Send each char of string till the NULL */
	{
		LCD_Char (str[i]);							/* Call LCD data write */
	}
}

void LCD_String_xy (char row, char pos, char *str)	/* Send string to LCD function */
{
	if (row == 1)
		LCD_Command((pos & 0x0F)|0x80);				/* Command of first row and required position<16 */
	else if (row == 2)
		LCD_Command((pos & 0x0F)|0xC0);				/* Command of Second row and required position<16 */
	LCD_String(str);								/* Call LCD string function */
}

void LCD_Clear (void)								/* LCD clear function */
{
	LCD_Command (0x01);								/* Clear LCD command */
	LCD_Command (0x80);								/* 8 is for first line and 0 is for 0th position */
}
