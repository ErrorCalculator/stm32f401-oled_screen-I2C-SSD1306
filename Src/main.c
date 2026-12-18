#include "stm32f4xx.h"
#include "string.h"
#include "stdlib.h"

void I2C1_Init(void);
void I2C1_Write(uint8_t addr, uint8_t reg, uint8_t data);
void OLED_Init(void);

void OLED_DrawPixel(uint8_t x, uint8_t y);
void OLED_Update(void);

void OLED_Clear(void);
void OLED_DrawLine(int x0, int y0, int x1, int y1);

uint8_t oled_buffer[1024] = {0};

void I2C1_Init(void) {
    // 1. Включаем тактирование GPIOB и модуля I2C1 (шина APB1)
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;

    // 2. Настраиваем PB6 и PB7 в режим Alternate Function (10)
    GPIOB->MODER &= ~((3U << 12) | (3U << 14));
    GPIOB->MODER |= (2U << 12) | (2U << 14);

    // 3. Обязательно Open-Drain (1) для PB6 и PB7!
    GPIOB->OTYPER |= (1U << 6) | (1U << 7);

    // 4. Максимальная скорость переключения фронтов (High speed = 11)
    GPIOB->OSPEEDR |= (3U << 12) | (3U << 14);

    // 5. Подтяжка к плюсу Pull-Up (01)
    GPIOB->PUPDR &= ~((3U << 12) | (3U << 14));
    GPIOB->PUPDR |= (1U << 12) | (1U << 14);

    // 6. Выбираем AF4 (I2C1) для PB6 (биты 24-27) и PB7 (биты 28-31)
    GPIOB->AFR[0] &= ~((0xFU << 24) | (0xFU << 28));
    GPIOB->AFR[0] |= (4U << 24) | (4U << 28);

    // 7. Программный сброс I2C1 (на случай, если шина зависла)
    I2C1->CR1 |= I2C_CR1_SWRST;
    I2C1->CR1 &= ~I2C_CR1_SWRST;

    // 8. Настройка скорости 100 кГц при частоте шины APB1 = 16 МГц
    I2C1->CR2 = 16;          // Частота периферии в МГц
    I2C1->CCR = 80;          // 16 МГц / (2 * 100 кГц) = 80
    I2C1->TRISE = 17;        // Максимальное время нарастания фронта (16 + 1)

    // 9. Включаем сам модуль I2C1
    I2C1->CR1 |= I2C_CR1_PE;
}
void I2C1_Write(uint8_t addr, uint8_t reg, uint8_t data) {
    while (I2C1->SR2 & I2C_SR2_BUSY);      // Ждём, пока шина освободится

    I2C1->CR1 |= I2C_CR1_START;            // Генерируем сигнал START
    while (!(I2C1->SR1 & I2C_SR1_SB));     // Ждём подтверждения START

    I2C1->DR = (addr << 1);                // Шлём адрес экрана (0x3C << 1 = 0x78)
    while (!(I2C1->SR1 & I2C_SR1_ADDR));   // Ждём ответа ACK от экрана!
    (void)I2C1->SR2;                       // Сбрасываем флаг ADDR чтением SR2

    I2C1->DR = reg;                        // 0x00 (команда) или 0x40 (пиксели)
    while (!(I2C1->SR1 & I2C_SR1_TXE));

    I2C1->DR = data;                       // Сам байт команды или пикселей
    while (!(I2C1->SR1 & I2C_SR1_BTF));    // Ждём окончания передачи

    I2C1->CR1 |= I2C_CR1_STOP;             // Генерируем сигнал STOP
}
void OLED_Init(void) {
    I2C1_Write(0x3C, 0x00, 0xAE); // Выключить дисплей на время настройки
    I2C1_Write(0x3C, 0x00, 0xA8); // Multiplex Ratio
    I2C1_Write(0x3C, 0x00, 0x3F); // 64 строки
    I2C1_Write(0x3C, 0x00, 0x8D); // Включить Charge Pump
    I2C1_Write(0x3C, 0x00, 0x14);
    I2C1_Write(0x3C, 0x00, 0x81); // Контрастность
    I2C1_Write(0x3C, 0x00, 0xFF); // Или для прикола 0x05
    I2C1_Write(0x3C, 0x00, 0xAF); // Включить дисплей!

    I2C1_Write(0x3C, 0x00, 0x20);
    I2C1_Write(0x3C, 0x00, 0x00);
    I2C1_Write(0x3C, 0x00, 0xA4); // Зажечь ВСЕ пиксели белым! Или для прикола 0xA4
}
void OLED_DrawPixel(uint8_t x, uint8_t y){
	oled_buffer[x + (y / 8) * 128] |= (1U << (y % 8));
}
void OLED_Update(void){
	I2C1_Write(0x3C, 0x00, 0x21); // Задаём границы столбцов:
	I2C1_Write(0x3C, 0x00, 0);    // от 0
	I2C1_Write(0x3C, 0x00, 127);  // до 127

	I2C1_Write(0x3C, 0x00, 0x22); // Задаём границы страниц:
	I2C1_Write(0x3C, 0x00, 0);    // от 0
	I2C1_Write(0x3C, 0x00, 7);    // до 7


    for(int i = 0; i < 1024; i++){
    	I2C1_Write(0x3C, 0x40, oled_buffer[i]);
    }
}
void OLED_Clear(void){
	memset(oled_buffer, 0, 1024);
}
void OLED_DrawLine(int x0, int y0, int x1, int y1) {
    int dx = abs(x1 - x0);
    int sx = (x0 < x1) ? 1 : -1;
    int dy = -abs(y1 - y0);
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;

    while (1) {
        if (x0 >= 0 && x0 < 128 && y0 >= 0 && y0 < 64) {
            OLED_DrawPixel(x0, y0);
        }
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}
int main(void) {
    I2C1_Init();   // Включаем шину I2C1 на пинах PB6 и PB7
    OLED_Init();   // Включаем экран и зажигаем все пиксели белым (команда 0xA5)

    OLED_Clear();
    OLED_DrawLine(0, 0, 127, 0);     // Верх
    OLED_DrawLine(127, 0, 127, 63);  // Право
    OLED_DrawLine(127, 63, 0, 63);   // Низ
    OLED_DrawLine(0, 63, 0, 0);      // Лево
    OLED_DrawLine(0, 0, 127, 63);    // Диагональ 1
    OLED_DrawLine(127, 0, 0, 63);    // Диагональ 2
    OLED_Update();
    while (1) {
    }
}



