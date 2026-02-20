#include "ch32fun.h"
#include "stdio.h"
#include "stdbool.h"

#include "linear_maths.h"
#include "../CH32V003_lib_i2c/lib_i2c.h"

#define LTC3888_ADDR 0x5A

volatile bool up = false;

i2c_device_t dev = {
	.clkr = I2C_CLK_400KHZ,
	.type = I2C_ADDR_7BIT,
	.addr = 0x5A,
	.regb = 1,
	.tout = 2000,
};


void EXTI7_0_IRQHandler( void ) __attribute__((interrupt));
void EXTI7_0_IRQHandler( void ) 
{

	// Write the higher voltage to the LTC3888

	printf("Interrupt triggered\n");

		uint16_t setpoint = 0x1800;
		uint8_t buf[2] = {setpoint & 0xFF, (setpoint >> 8) & 0xFF};
		i2c_write_reg(&dev, 0x21, buf, 2); // Write the Output Voltage register
		Delay_Ms(5);
		setpoint = 0x1000;
		uint8_t buf2[2] = {setpoint & 0xFF, (setpoint >> 8) & 0xFF};
		i2c_write_reg(&dev, 0x21, buf2, 2); // Write the Output Voltage register
		printf("Setpoint written: %x\n", setpoint);

	Delay_Ms(100);
	// Acknowledge the interrupt
	EXTI->INTFR = EXTI_Line5;
}

void i2c_scan_callback(const uint8_t addr)
{
	printf("Address: 0x%02X Responded.\n", addr);
}

int main()
{
	
	SystemInit();
	Delay_Ms( 100 );
	printf("Interrupt initialise\n");

	// Enable GPIOC and GPIOD
	RCC->APB2PCENR |= RCC_APB2Periph_GPIOD | RCC_APB2Periph_GPIOC| RCC_APB2Periph_AFIO;

	// Enable I2c


	// Initialise the I2C Interface
	if(i2c_init(&dev) != I2C_OK) printf("Failed to init the I2C Bus\n");

	// Initialising I2C causes the pins to transition from LOW to HIGH.
	// Wait 100ms to allow the I2C Device to timeout and ignore the transition.
	// Otherwise, an extra 1-bit will be added to the next transmission
	Delay_Ms(1000);

	GPIOD->CFGLR &= ~(0xf<<(4*5)); //clear values
	GPIOD->CFGLR |= (GPIO_CNF_IN_PUPD)<<(4*5); //set new ones
	//1 = pull-up, 0 = pull-down
	GPIOD->OUTDR |= 1<<5;

	AFIO->EXTICR = AFIO_EXTICR_EXTI5_PD;
	EXTI->INTENR = EXTI_INTENR_MR5; // Enable EXT5
	EXTI->FTENR = EXTI_FTENR_TR5;  // Falling edge trigger

	// enable interrupt
	NVIC_EnableIRQ( EXTI7_0_IRQn );

	while(1) {
		// Communicate with the LTC3888 over PMBus and retrieve output voltage
		uint8_t buf[2];

		i2c_read_reg(&dev, 0x8b, buf, 2); // Read the Output Voltage register

		uint32_t raw_data = (buf[1] << 8) | buf[0];
		printf("Raw data: %x \n", raw_data);


		Delay_Ms( 100 );
	}
}