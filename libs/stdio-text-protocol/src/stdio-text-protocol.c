#include "stdio-text-protocol/protocol.h"
#include "pico/stdlib.h"
#include <string.h>

static char buf[STDIO_TEXT_PROTOCOL_LINE_SIZE];
static uint32_t len = 0;
static bool truncated = false;
static command_t cmd;

void stdio_text_protocol_init(void) {
    len = 0; truncated = false;
}

const command_t *stdio_text_protocol_handle(void) {
    int c = getchar_timeout_us(0);
    if (c == PICO_ERROR_TIMEOUT) return NULL;

    if (c == '\r' || c == '\n') {
        if (len == 0) return NULL;
        putchar('\n');
        buf[len] = '\0';
        
        cmd.name = NULL;
        cmd.argc = 0;
        cmd.truncated = truncated;

        char *p = buf;
        bool in_word = false;
        for (uint32_t i = 0; i <= len; i++) {
            if (buf[i] == ' ' || buf[i] == '\0') {
                buf[i] = '\0';
                if (in_word) {
                    if (cmd.name == NULL) {
                        cmd.name = p;
                    } else if (cmd.argc < STDIO_TEXT_PROTOCOL_MAX_ARGS) {
                        cmd.argv[cmd.argc++] = p;
                    } else {
                        cmd.truncated = true;
                    }
                    in_word = false;
                }
            } else {
                if (!in_word) {
                    p = &buf[i];
                    in_word = true;
                }
            }
        }
        
        len = 0;
        truncated = false;
        if (cmd.name != NULL) return &cmd;
        return NULL;
    }

    if (c == 0x08 || c == 0x7F) {
        if (len > 0) {
            len--;
            truncated = false;
            putchar('\b'); 
            putchar(' '); 
            putchar('\b');
        }
        return NULL;
    }

    if (c >= 0x20 && c <= 0x7E) {
        if (len < STDIO_TEXT_PROTOCOL_LINE_SIZE - 1) {
            buf[len++] = (char)c;
            putchar(c);
        } else {
            truncated = true;
        }
    }
    return NULL;
}