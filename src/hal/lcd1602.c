#include "lcd1602.h"
#include <stdbool.h>
#include "mcal_gpio.h"
#include "mcal_rcc.h"
#include "mcal_systick.h"
#include "project_config.h"

#define LCD_CMD_CLEAR_DISPLAY  (0x01U)
#define LCD_CMD_FUNCTION_SET   (0x28U)
#define LCD_CMD_DISPLAY_ON     (0x0CU)
#define LCD_CMD_ENTRY_MODE     (0x06U)
#define LCD_CMD_SET_DDRAM      (0x80U)
#define LCD_DEGREE_CHAR        ((char)0xDF)

static char g_cached_lines[2][LCD1602_COLUMNS];
static bool g_cache_valid;

static void lcd_write_pin(GPIO_TypeDef *port, uint8_t pin, uint8_t value)
{
    gpio_write_pin(port, pin, value);
}

static void lcd_pulse_enable(void)
{
    lcd_write_pin(LCD1602_EN_PORT, LCD1602_EN_PIN, 1U);
    delay_us(1U);
    lcd_write_pin(LCD1602_EN_PORT, LCD1602_EN_PIN, 0U);
    delay_us(50U);
}

static void lcd_write_nibble(uint8_t nibble)
{
    lcd_write_pin(LCD1602_D4_PORT, LCD1602_D4_PIN, (uint8_t)((nibble >> 0U) & 1U));
    lcd_write_pin(LCD1602_D5_PORT, LCD1602_D5_PIN, (uint8_t)((nibble >> 1U) & 1U));
    lcd_write_pin(LCD1602_D6_PORT, LCD1602_D6_PIN, (uint8_t)((nibble >> 2U) & 1U));
    lcd_write_pin(LCD1602_D7_PORT, LCD1602_D7_PIN, (uint8_t)((nibble >> 3U) & 1U));
    lcd_pulse_enable();
}

static void lcd_write_byte(uint8_t value, uint8_t rs)
{
    lcd_write_pin(LCD1602_RS_PORT, LCD1602_RS_PIN, rs);
    lcd_write_nibble((uint8_t)(value >> 4U));
    lcd_write_nibble((uint8_t)(value & 0x0FU));
}

static void lcd_command(uint8_t command)
{
    lcd_write_byte(command, 0U);

    if ((command == LCD_CMD_CLEAR_DISPLAY) || (command == 0x02U))
    {
        delay_ms(2U);
    }
}

static void lcd_data(uint8_t data)
{
    lcd_write_byte(data, 1U);
}

static void lcd_set_cursor(uint8_t row, uint8_t column)
{
    const uint8_t row_offsets[2] = {0x00U, 0x40U};
    lcd_command((uint8_t)(LCD_CMD_SET_DDRAM | row_offsets[row] | column));
}

static void lcd_configure_gpio(void)
{
    rcc_enable_gpio_port(LCD1602_RS_PORT);
    rcc_enable_gpio_port(LCD1602_EN_PORT);
    rcc_enable_gpio_port(LCD1602_D4_PORT);
    rcc_enable_gpio_port(LCD1602_D5_PORT);
    rcc_enable_gpio_port(LCD1602_D6_PORT);
    rcc_enable_gpio_port(LCD1602_D7_PORT);

    gpio_configure_pin(LCD1602_RS_PORT, LCD1602_RS_PIN, GPIO_MODE_OUTPUT,
                       GPIO_OTYPE_PUSH_PULL, GPIO_SPEED_LOW, GPIO_PULL_NONE, 0U);
    gpio_configure_pin(LCD1602_EN_PORT, LCD1602_EN_PIN, GPIO_MODE_OUTPUT,
                       GPIO_OTYPE_PUSH_PULL, GPIO_SPEED_LOW, GPIO_PULL_NONE, 0U);
    gpio_configure_pin(LCD1602_D4_PORT, LCD1602_D4_PIN, GPIO_MODE_OUTPUT,
                       GPIO_OTYPE_PUSH_PULL, GPIO_SPEED_LOW, GPIO_PULL_NONE, 0U);
    gpio_configure_pin(LCD1602_D5_PORT, LCD1602_D5_PIN, GPIO_MODE_OUTPUT,
                       GPIO_OTYPE_PUSH_PULL, GPIO_SPEED_LOW, GPIO_PULL_NONE, 0U);
    gpio_configure_pin(LCD1602_D6_PORT, LCD1602_D6_PIN, GPIO_MODE_OUTPUT,
                       GPIO_OTYPE_PUSH_PULL, GPIO_SPEED_LOW, GPIO_PULL_NONE, 0U);
    gpio_configure_pin(LCD1602_D7_PORT, LCD1602_D7_PIN, GPIO_MODE_OUTPUT,
                       GPIO_OTYPE_PUSH_PULL, GPIO_SPEED_LOW, GPIO_PULL_NONE, 0U);
}

static void fill_spaces(char line[LCD1602_COLUMNS])
{
    for (uint8_t i = 0U; i < LCD1602_COLUMNS; i++)
    {
        line[i] = ' ';
    }
}

static uint8_t append_u16(char *line, uint8_t index, uint16_t value)
{
    char temp[5];
    uint8_t count = 0U;

    do
    {
        temp[count++] = (char)('0' + (value % 10U));
        value /= 10U;
    } while ((value != 0U) && (count < sizeof(temp)));

    while (count > 0U)
    {
        line[index++] = temp[--count];
    }

    return index;
}

static void make_temperature_line(char line[LCD1602_COLUMNS], int16_t temperature_tenths_c)
{
    uint8_t index = 0U;
    uint16_t magnitude;

    fill_spaces(line);

    line[index++] = 'T';
    line[index++] = 'e';
    line[index++] = 'm';
    line[index++] = 'p';
    line[index++] = ':';
    line[index++] = ' ';

    if (temperature_tenths_c < 0)
    {
        line[index++] = '-';
        magnitude = (uint16_t)(-temperature_tenths_c);
    }
    else
    {
        magnitude = (uint16_t)temperature_tenths_c;
    }

    index = append_u16(line, index, (uint16_t)(magnitude / 10U));
    line[index++] = '.';
    line[index++] = (char)('0' + (magnitude % 10U));
    line[index++] = ' ';
    line[index++] = LCD_DEGREE_CHAR;
    line[index++] = 'C';
}

static void make_fan_line(char line[LCD1602_COLUMNS], uint8_t duty_percent)
{
    uint8_t index = 0U;

    fill_spaces(line);
    line[index++] = 'F';
    line[index++] = 'a';
    line[index++] = 'n';
    line[index++] = ':';
    line[index++] = ' ';

    if (duty_percent < 100U)
    {
        line[index++] = ' ';
    }

    if (duty_percent < 10U)
    {
        line[index++] = ' ';
    }

    index = append_u16(line, index, duty_percent);
    line[index++] = '%';
}

static void make_overheat_line(char line[LCD1602_COLUMNS], uint8_t duty_percent)
{
    const char prefix[] = "OVERHEAT Fan";
    uint8_t index = 0U;

    fill_spaces(line);

    for (uint8_t i = 0U; i < (sizeof(prefix) - 1U); i++)
    {
        line[index++] = prefix[i];
    }

    index = append_u16(line, index, duty_percent);
    line[index++] = '%';
}

void lcd1602_init(void)
{
    lcd_configure_gpio();

    lcd_write_pin(LCD1602_RS_PORT, LCD1602_RS_PIN, 0U);
    lcd_write_pin(LCD1602_EN_PORT, LCD1602_EN_PIN, 0U);

    delay_ms(40U);

    lcd_write_nibble(0x03U);
    delay_ms(5U);
    lcd_write_nibble(0x03U);
    delay_us(150U);
    lcd_write_nibble(0x03U);
    delay_us(150U);
    lcd_write_nibble(0x02U);

    lcd_command(LCD_CMD_FUNCTION_SET);
    lcd_command(LCD_CMD_DISPLAY_ON);
    lcd_command(LCD_CMD_CLEAR_DISPLAY);
    lcd_command(LCD_CMD_ENTRY_MODE);

    for (uint8_t row = 0U; row < 2U; row++)
    {
        for (uint8_t column = 0U; column < LCD1602_COLUMNS; column++)
        {
            g_cached_lines[row][column] = '\0';
        }
    }
    g_cache_valid = true;
}

void lcd1602_write_line(uint8_t row, const char text[LCD1602_COLUMNS])
{
    if (row > 1U)
    {
        return;
    }

    uint8_t column = 0U;
    while (column < LCD1602_COLUMNS)
    {
        if ((!g_cache_valid) || (g_cached_lines[row][column] != text[column]))
        {
            lcd_set_cursor(row, column);

            do
            {
                lcd_data((uint8_t)text[column]);
                g_cached_lines[row][column] = text[column];
                column++;
            } while ((column < LCD1602_COLUMNS)
                     && ((!g_cache_valid) || (g_cached_lines[row][column] != text[column])));
        }
        else
        {
            column++;
        }
    }
}

void lcd1602_show_temperature(int16_t temperature_tenths_c)
{
    char line[LCD1602_COLUMNS];
    make_temperature_line(line, temperature_tenths_c);
    lcd1602_write_line(0U, line);
}

void lcd1602_show_fan(uint8_t duty_percent)
{
    char line[LCD1602_COLUMNS];
    make_fan_line(line, duty_percent);
    lcd1602_write_line(1U, line);
}

void lcd1602_show_overheat(uint8_t duty_percent)
{
    char line[LCD1602_COLUMNS];
    make_overheat_line(line, duty_percent);
    lcd1602_write_line(1U, line);
}
