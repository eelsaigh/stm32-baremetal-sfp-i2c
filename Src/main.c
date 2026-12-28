
#include <stdint.h> // contains uint8/16/32_t definitions


int main(void){
	// to turn on the GPIO clock
	volatile uint32_t *rcc_ahb2enr = (volatile uint32_t *)0x4002104C; // casts the address of the reset and clock control into a pointer to a 32 bit hardware register
	*rcc_ahb2enr |= (1<<0);// dereferences pointer and turns bit 1 ON hence now port a is awake

	// power switch for port A is now on


	// to set PA5 to output mode
	volatile uint32_t *gpioa_moder = (volatile uint32_t *)0x48000000; // 32 bit pointer of type volatile aimed at the physical address of gpioa moder
	*gpioa_moder &= ~(0x3<<10); // clears bits 11 and 10 to 00. Must do this because the stm32L4 pins boot up in 11(Output Mode)
	*gpioa_moder |= (0x1 <<10); // freshly switches pin PA5 to 01(output mode) : now it can drive LED to 3.3V

	// pin PA5 now is configured as an output

	// unlike MODER which uses 2 bits per pin, GPIOA_ODR (output data register) uses
	// 1 bit per pin, 1 outputs 3.3V (LED ON) and 0 outputs 0V (LED OFF)
	// so Pin PA5 is simply bit 5

	// toggle PA5 in GPIOA_ODR

	volatile uint32_t *gpioa_odr = (volatile uint32_t *)0x48000014; // 32 bit pointer of type volatile aimed at the physical address of gpioa odr
	while(1){ // infinite loop so chip doesnt stop running
		*gpioa_odr ^= (1<<5); // toggles bit 5, if bit 5 is 0 it becomes 1 (ON) if its ON(1) it becomes 0, other 31 bits remain untouched
		for (volatile uint32_t i=0; i<200000; i++);// busy wait delay, cpu counts to 199,999 . without this chip would toggle pa5 thousands of times per sec, the LED would be dim and solid instead of blinking
		}
	}

	// now we are ready to flash nucleo





















