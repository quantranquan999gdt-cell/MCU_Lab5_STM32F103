#include "command_parser.h"
#include <string.h>

#define CMD_MAX_LEN 10

uint8_t buffer[MAX_BUFFER_SIZE];
volatile uint8_t index_buffer = 0;
volatile uint8_t buffer_flag = 0;

uint8_t command_flag = 0;
uint8_t command_data = CMD_NONE;

typedef enum {
    CMD_WAIT_START,
    CMD_READING
} ParserState;

static ParserState parser_state = CMD_WAIT_START;
static uint8_t read_index = 0;
static char cmd_str[CMD_MAX_LEN];
static uint8_t cmd_len = 0;

void command_parser_fsm(void) {
    while (read_index != index_buffer) {
        uint8_t ch = buffer[read_index++];
        if (read_index >= MAX_BUFFER_SIZE) {
            read_index = 0;
        }

        switch (parser_state) {
        case CMD_WAIT_START:
            if (ch == '!') {
                cmd_len = 0;
                parser_state = CMD_READING;
            }
            break;

        case CMD_READING:
            if (ch == '!') {
                // Gap '!' moi -> bat dau lai tu dau
                cmd_len = 0;
            } else if (ch == '#') {
                cmd_str[cmd_len] = '\0';
                if (strcmp(cmd_str, "RST") == 0) {
                    command_data = CMD_RST;
                    command_flag = 1;
                } else if (strcmp(cmd_str, "OK") == 0) {
                    command_data = CMD_OK;
                    command_flag = 1;
                }
                parser_state = CMD_WAIT_START;
            } else {
                if (cmd_len < CMD_MAX_LEN - 1) {
                    cmd_str[cmd_len++] = (char)ch;
                } else {
                    // Chuoi qua dai -> bo qua va cho '!' moi
                    parser_state = CMD_WAIT_START;
                }
            }
            break;
        }
    }
}
