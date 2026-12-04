#include "stm32f4xx_conf.h"

/* <spi1>
 * usage: mpu6500 (imu)
 * cs: gpio_pin_a_4
 * sck: gpio_pin_a_5
 * miso: gpio_pin_a_6
 * mosi: gpio_pin_a_7
 */
void spi1_init(void)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);

	GPIO_PinAFConfig(GPIOA, GPIO_PinSource5, GPIO_AF_SPI1);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource6, GPIO_AF_SPI1);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource7, GPIO_AF_SPI1);

	GPIO_InitTypeDef GPIO_InitStruct = {
		.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7,
		.GPIO_Mode = GPIO_Mode_AF,
		.GPIO_Speed = GPIO_Speed_50MHz,
		.GPIO_OType = GPIO_OType_PP,
		.GPIO_PuPd = GPIO_PuPd_UP
	};
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	/* Chip select pin */
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	/* 停用 Discovery 板上的 LIS3DSH（CS = PE3，拉高），避免它佔用 MISO */
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_Init(GPIOE, &GPIO_InitStruct);
	GPIO_SetBits(GPIOE, GPIO_Pin_3);

	SPI_InitTypeDef SPI_InitStruct = {
		.SPI_Direction = SPI_Direction_2Lines_FullDuplex,
		.SPI_Mode = SPI_Mode_Master,
		.SPI_DataSize = SPI_DataSize_8b,
		.SPI_CPOL = SPI_CPOL_High,
		.SPI_CPHA = SPI_CPHA_2Edge,
		.SPI_NSS = SPI_NSS_Soft,
		.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_128, /* 84MHz/128 = 656kHz: MPU9250 register writes need <= 1MHz */
		.SPI_FirstBit = SPI_FirstBit_MSB,
		.SPI_CRCPolynomial = 7
	};
	SPI_Init(SPI1, &SPI_InitStruct);

	SPI_Cmd(SPI1, ENABLE);
}

uint8_t spi_read_write(SPI_TypeDef *spi_channel, uint8_t data)
{
	while(SPI_I2S_GetFlagStatus(spi_channel, SPI_FLAG_TXE) == RESET);
	SPI_I2S_SendData(spi_channel, data);
	while(SPI_I2S_GetFlagStatus(spi_channel, SPI_FLAG_RXNE) == RESET);
	return SPI_I2S_ReceiveData(spi_channel);
}

/* change SPI clock at runtime, e.g. SPI_BaudRatePrescaler_16 -> 84MHz/16 = 5.25MHz */
void spi_set_prescaler(SPI_TypeDef *spi_channel, uint16_t prescaler)
{
	SPI_Cmd(spi_channel, DISABLE);
	spi_channel->CR1 = (spi_channel->CR1 & ~SPI_CR1_BR) | prescaler;
	SPI_Cmd(spi_channel, ENABLE);
}