#include "uart_communication.h"
#include "command_parser.h"
#include "software_timer.h"
#include <stdio.h>
#include <string.h>

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

typedef enum {
    COMM_IDLE,
    COMM_WAIT_OK
} CommState;

static CommState comm_state = COMM_IDLE;
static uint32_t adc_value = 0;
static char tx_buf[32];

static void send_adc_packet(void) {
    sprintf(tx_buf, "\r\n!ADC=%lu#\r\n", (unsigned long)adc_value);
    HAL_UART_Transmit(&huart2, (uint8_t *)tx_buf, strlen(tx_buf), 100);
}

void uart_communication_fsm(void) {
    switch (comm_state) {
    case COMM_IDLE:
        if (command_flag == 1) {
            command_flag = 0;
            if (command_data == CMD_RST) {
                adc_value = HAL_ADC_GetValue(&hadc1);
                send_adc_packet();
                setTimer(0, 3000);
                comm_state = COMM_WAIT_OK;
            }
        }
        break;

    case COMM_WAIT_OK:
        if (command_flag == 1) {
            command_flag = 0;
            if (command_data == CMD_OK) {
                comm_state = COMM_IDLE;
            } else if (command_data == CMD_RST) {
                // Neu gui !RST# moi -> doc gia tri ADC moi va reset 3s
                adc_value = HAL_ADC_GetValue(&hadc1);
                send_adc_packet();
                setTimer(0, 3000);
            }
        } else if (isTimerExpired(0)) {
            // Timeout 3s -> gui lai gia tri ADC cu
            send_adc_packet();
            setTimer(0, 3000);
        }
        break;
    }
}
