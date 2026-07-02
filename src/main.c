#include "stm32f4xx.h"
#include <stdio.h>
#include <stdint.h>

void initUart() {
    //PA9 TX1
    //PA10 RX1
    //UART1 - AF07
    //USART1 = APB2
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    GPIOA->MODER &= ~(GPIO_MODER_MODER9_Msk | GPIO_MODER_MODER10_Msk);
    GPIOA->MODER |= GPIO_MODER_MODER9_1;
    GPIOA->MODER |= GPIO_MODER_MODER10_1;
    GPIOA->AFR[1] &= ~((0xF << GPIO_AFRH_AFSEL9_Pos) | (0xF << GPIO_AFRH_AFSEL10_Pos));
    GPIOA->AFR[1] |= ((7 << GPIO_AFRH_AFSEL9_Pos) | (7 << GPIO_AFRH_AFSEL10_Pos));
    USART1->CR1 |= USART_CR1_UE;
    USART1->CR1 &= ~USART_CR1_M;
    USART1->CR2 &= ~USART_CR2_STOP_Msk;//00 - 1 stop bit
    USART1->BRR = (8 << USART_BRR_DIV_Mantissa_Pos) | (11 << USART_BRR_DIV_Fraction_Pos);
    USART1->CR1 |= USART_CR1_RE;
    //TODO: add parity bit configuration: 00(none) by default according to observation but just in case
    //USART1->CR1->PCE - parity control enable; USART1->CR1->PS - parity selection (0 - even, 1 - odd)

    //enable usart by writing UE bit in USART_CR1 to 1
    //programm the M bit in usart CR1 to define word length
    //programm number of stop bits in cr2
    //select DMA enable (DMAR) in USART_CR3 if multibuffer communication is to take place
    //usart_brr - select baud rate (mantisa + val) (according to table)
    //set RE bit in usart_cr1 to send idle frame to begin transmission

    //SR->RXNE bit is set when the data is received and written from the shift register to the data register (DR register)
    //in single buffer mode, clearing the RXNE bit is performed by a software read to the USART->DR register or manual set 0 to RXNE
}

void readUart() {
    if(USART1->SR & USART_SR_RXNE) {
        uint8_t data = USART1->DR;
        printf("%d", data);
    }
}

int main(void) {
    initUart();
    while(1) {
        readUart();
    }
    return 0;
}