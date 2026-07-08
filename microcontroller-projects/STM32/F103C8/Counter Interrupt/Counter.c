#include <stm32f10x.h>

void delay_ms(uint16_t t) {
    volatile unsigned long l = 0;
    for(uint16_t i = 0; i < t; i++)
        for(l = 0; l < 6000; l++)
        { }
}


int8_t counter = 0; 
const uint8_t sevenLookup[] = {~0x3F,~0x06, ~0x5B, ~0x4F, ~0x66, ~0x6D, ~0x7D,~0x07, ~0x7F, ~0x6F };

void EXTI0_IRQHandler() 
{  
    if ((GPIOA->IDR & (1 << 0)) != 0) { 
        counter++; /* increase a variable */
        if (counter > 9) {
            counter = 0; 
        }
        GPIOB->ODR = sevenLookup[counter]; 
    }
    
    EXTI->PR = (1<<0); /* clear the Pending flag */
}

void EXTI1_IRQHandler() 
{
    
    if ((GPIOA->IDR & (1 << 1)) != 0) { 
        counter--; 
        if (counter < 0) {
            counter = 9;
        }
        GPIOB->ODR = sevenLookup[counter];  
    }
    
    EXTI->PR = (1<<1); /* clear the flag */
}

int main()
{
    
    RCC->APB2ENR |= 0xFD; 
  
    GPIOA->CRL = 0x44444488; /* PA0 and PA1 */   
    GPIOA->ODR &= ~(0x03); /* Pull-Down ODR*/
  
    GPIOB->CRL = 0x43333333;  /* PB0-PB6 output*/
 
		AFIO->EXTICR[0] = 0x0000;
    
  
    EXTI->RTSR |= 0x03; /* rising edge */
    EXTI->FTSR &= ~(0x03); /* dis falling edge */
    
    
    EXTI->IMR |= 0x03; 
    
  
    NVIC_EnableIRQ(EXTI0_IRQn); 
    NVIC_EnableIRQ(EXTI1_IRQn); 

   
    GPIOB->ODR = sevenLookup[0]; 

    while(1)
    {}
}