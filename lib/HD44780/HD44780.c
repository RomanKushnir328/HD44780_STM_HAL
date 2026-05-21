#include "HD44780.h"
#include "stm32f1xx_hal_gpio.h"
#include <stdint.h>
#include <string.h>
// #include <cstdint>

static const uint8_t HD44780_SECOND_LINE_ADDRESS = 0x40;

static const uint8_t HD44780_TAB_SIZE = 4;

static const uint8_t HD44780_CMD_CLEAR_DISPLAY = 0X01;

static const uint8_t HD44780_CMD_RETURN_HOME = 0X02;

static const uint8_t HD44780_CMD_ENTRY_MODE_SET = 0x04;
static const uint8_t HD44780_FLG_DIR_RTL = 0x00;
static const uint8_t HD44780_FLG_DIR_LTR = 0x02;
static const uint8_t HD44780_FLG_DISPLAY_NOSHIFT = 0x00;
static const uint8_t HD44780_FLG_DISPLAY_SHIFT = 0x01;

static const uint8_t HD44780_CMD_DISPLAY_CONTROL = 0x08;
static const uint8_t HD44780_FLG_DISPLAY_OFF = 0x00;
static const uint8_t HD44780_FLG_DISPLAY_ON = 0x04;
static const uint8_t HD44780_FLG_CURSOR_OFF = 0x00;
static const uint8_t HD44780_FLG_CURSOR_ON = 0x02;
static const uint8_t HD44780_FLG_BLINK_OFF = 0x00;
static const uint8_t HD44780_FLG_BLINK_ON = 0x01;

static const uint8_t HD44780_CMD_CURSOR_DISPLAY_SHIFT = 0x10;
// static const uint8_t HD44780_FLG_SHIFT_CURSOR = 0x00;
static const uint8_t HD44780_FLG_SHIFT_DISPLAY = 0x08;
static const uint8_t HD44780_FLG_SHIFT_LTR = 0x00;
static const uint8_t HD44780_FLG_SHIFT_RTL = 0x04;

static const uint8_t HD44780_CMD_FUNCTION_SET = 0x20;
static const uint8_t HD44780_FLG_DATA_LEN_4BIT = 0x00;
static const uint8_t HD44780_FLG_DATA_LEN_8BIT = 0x10;
static const uint8_t HD44780_FLG_1_LINE = 0x00;
static const uint8_t HD44780_FLG_2_LINE = 0x08;
static const uint8_t HD44780_FLG_FONT_5X8 = 0x00;
static const uint8_t HD44780_FLG_FONT_5X10 = 0x04;

static const uint8_t HD44780_CMD_SET_CGRAM_ADDRESS = 0x40;

static const uint8_t HD44780_CMD_SET_DDRAM_ADDRESS = 0x80;

static const uint8_t HD44780_CMD_READ_BUSYFLAG_AND_ADDRESS = 0X07;

static const uint8_t DELAY_LOOP_CYCLES = 9;

static uint32_t delay_loop_time = 0;

static void delay_init() {
  if (!delay_loop_time) {
    delay_loop_time =
        ((uint64_t)1000000000 * DELAY_LOOP_CYCLES) / SystemCoreClock;
  }
}

#pragma GCC optimize("O0")

static inline __attribute__((always_inline)) void delay_ns(uint32_t ns) {
  volatile uint32_t counter = ns / delay_loop_time;

  while (counter--)
    ;
}

#pragma GCC pop_options

#define delay_us(us) delay_ns(us * 1000)

#define delay_ms(ms) delay_ns(ms * 1000000)

static inline void HD44780_init_pin(GPIO_TypeDef *gpio, const uint16_t pin,
                                    const uint32_t mode);
static void HD44780_data_pins_init(const HD44780 *lcd);
static void HD44780_write_command(const HD44780 *lcd, const uint8_t command);
static void HD44780_push_value(const HD44780 *lcd, bool rs, uint8_t data);

void HD44780_init(const HD44780 *lcd) {
  delay_init();
  HD44780_init_pin(lcd->rs_gpio, lcd->rs_pin, GPIO_MODE_OUTPUT_PP);
  HD44780_init_pin(lcd->rw_gpio, lcd->rw_pin, GPIO_MODE_OUTPUT_PP);
  HD44780_init_pin(lcd->en_gpio, lcd->en_pin, GPIO_MODE_OUTPUT_PP);
  HAL_GPIO_WritePin(lcd->rs_gpio, lcd->rs_pin, RESET);
  HAL_GPIO_WritePin(lcd->rw_gpio, lcd->rw_pin, RESET);
  HAL_GPIO_WritePin(lcd->en_gpio, lcd->en_pin, RESET);

  HD44780_push_value(lcd, false, 0b00110000);

   HAL_Delay(1);

   HD44780_push_value(lcd, false, 0b00110100);

   HAL_Delay(1);

   HD44780_push_value(lcd, false, 0b00001000);

   HAL_Delay(1);

   HD44780_push_value(lcd, false, 0b00000001);

   HAL_Delay(1);

   HD44780_push_value(lcd, false, 0b00000110);

   HAL_Delay(1);

   HD44780_push_value(lcd, false, 0b00001100);

   HAL_Delay(1);

  HD44780_data_pins_init(lcd);
}

static inline void HD44780_init_pin(GPIO_TypeDef *gpio, uint16_t pin,
                                    uint32_t mode) {
  GPIO_InitTypeDef GPIO_InitStruct = {.Pin = pin,
                                      .Mode = mode,
                                      .Pull = GPIO_NOPULL,
                                      .Speed = GPIO_SPEED_FREQ_HIGH};
  HAL_GPIO_Init(gpio, &GPIO_InitStruct);
}

static void HD44780_data_pins_init(const HD44780 *lcd) {
  /*GPIO_init(lcd->d7_gpio, lcd->d7_pin, GPIO_MODE_OUTPUT_PP);
  GPIO_init(lcd->d6_gpio, lcd->d6_pin, GPIO_MODE_OUTPUT_PP);
  GPIO_init(lcd->d5_gpio, lcd->d5_pin, GPIO_MODE_OUTPUT_PP);
  GPIO_init(lcd->d4_gpio, lcd->d4_pin, GPIO_MODE_OUTPUT_PP);
  GPIO_init(lcd->d3_gpio, lcd->d3_pin, GPIO_MODE_OUTPUT_PP);
  GPIO_init(lcd->d2_gpio, lcd->d2_pin, GPIO_MODE_OUTPUT_PP);
  GPIO_init(lcd->d1_gpio, lcd->d1_pin, GPIO_MODE_OUTPUT_PP);
  GPIO_init(lcd->d0_gpio, lcd->d0_pin, GPIO_MODE_OUTPUT_PP); */
}

static void HD44780_push_value(const HD44780 *lcd, bool rs, uint8_t data) {
  HAL_GPIO_WritePin(lcd->rs_gpio, lcd->rs_pin, rs);
  HAL_GPIO_WritePin(lcd->en_gpio, lcd->en_pin, SET);

  HAL_GPIO_WritePin(lcd->d7_gpio, lcd->d7_pin,
                    data & (1 << 7) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(lcd->d6_gpio, lcd->d6_pin,
                    data & (1 << 6) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(lcd->d5_gpio, lcd->d5_pin,
                    data & (1 << 5) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(lcd->d4_gpio, lcd->d4_pin,
                    data & (1 << 4) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(lcd->d3_gpio, lcd->d3_pin,
                    data & (1 << 3) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(lcd->d2_gpio, lcd->d2_pin,
                    data & (1 << 2) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(lcd->d1_gpio, lcd->d1_pin,
                    data & (1 << 1) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(lcd->d0_gpio, lcd->d0_pin,
                    data & (1 << 0) ? GPIO_PIN_SET : GPIO_PIN_RESET);

  delay_ns(240);

  HAL_GPIO_WritePin(lcd->en_gpio, lcd->en_pin, RESET);
}

void HD44780_clear(const HD44780 *lcd) {
  HD44780_push_value(lcd, 0, HD44780_CMD_CLEAR_DISPLAY);
}

void HD44780_write_char(const HD44780 *lcd, char symbol) {
  HD44780_push_value(lcd, 1, symbol);
}

static void HD44780_write_command(const HD44780 *lcd,
                                         const uint8_t command) {
  HD44780_push_value(lcd, 0, command);
}

void HD44780_write_str(const HD44780 *lcd, const char str[]){
  size_t length = strlen(str);
  for (uint8_t i = 0; i < length; i++){
    HD44780_write_char(lcd, str[i]);
  }
}

void HD44780_move_cursor(const HD44780 *lcd, const uint8_t x, const uint8_t y){
  uint8_t start = y % 2; 
  uint8_t addr = start + x;
  HD44780_write_command(lcd, HD44780_CMD_SET_DDRAM_ADDRESS | addr);
}




