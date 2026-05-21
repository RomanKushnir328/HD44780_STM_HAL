#ifndef __HD44780_H__
#define __HD44780_H__
#include <stdbool.h>
//#include "stm32f103xb.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"
#endif

typedef struct {
  // 1   2   3  4  5  6 7  8  9  10 11 12 13 14
  // VSS GND VE RS RW E D0 D1 D2 D3 D4 D5 D6 D7
  GPIO_TypeDef *rs_gpio;
  GPIO_TypeDef *rw_gpio;
  GPIO_TypeDef *en_gpio;
  GPIO_TypeDef *d0_gpio;
  GPIO_TypeDef *d1_gpio;
  GPIO_TypeDef *d2_gpio;
  GPIO_TypeDef *d3_gpio;
  GPIO_TypeDef *d4_gpio;
  GPIO_TypeDef *d5_gpio;
  GPIO_TypeDef *d6_gpio;
  GPIO_TypeDef *d7_gpio;

  uint16_t rs_pin;
  uint16_t rw_pin;
  uint16_t en_pin;
  uint16_t d0_pin;
  uint16_t d1_pin;
  uint16_t d2_pin;
  uint16_t d3_pin;
  uint16_t d4_pin;
  uint16_t d5_pin;
  uint16_t d6_pin;
  uint16_t d7_pin;

  bool interface_8_bit;
} HD44780;

void HD44780_init(const HD44780 *lcd);

void HD44780_clear(const HD44780 *lcd);

void HD44780_write_char(const HD44780 *lcd, char symbol);

void HD44780_write_str(const HD44780 *lcd, const char str[]);

void HD44780_move_cursor(const HD44780 *lcd, const uint8_t x, const uint8_t y);