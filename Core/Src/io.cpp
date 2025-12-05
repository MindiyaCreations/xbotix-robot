#include "IO.h"
#include "main.h"
#include <stdbool.h>

void wait_button_press(int button_number){
    while(!get_button(button_number));
}

int get_button(int button_number){
    switch(button_number){
        case 1:
        	return HAL_GPIO_ReadPin (GPIOE, GPIO_PIN_0); // RED
            break;
        case 2:
        	return HAL_GPIO_ReadPin (GPIOE, GPIO_PIN_1); // BLUE
            break;
        case 3:
        	return HAL_GPIO_ReadPin (GPIOE, GPIO_PIN_2); // BLACK
            break;
        case 4:
        	return HAL_GPIO_ReadPin (GPIOE, GPIO_PIN_3); // SWITCH
            break;
    }
    return 0;
}

void buzzer(int cnt){
    for(int i=0;i<cnt;i++){
    	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, GPIO_PIN_SET);
    	HAL_Delay(100);
    	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, GPIO_PIN_RESET);
    	HAL_Delay(100);
    }
}

void set_laser(int state){
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, state == 1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
