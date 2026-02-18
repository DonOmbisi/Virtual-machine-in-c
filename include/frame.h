#ifndef CVM_FRAME_H
#define CVM_FRAME_H

#include <stdint.h>

/*
 * Generic frame info used by CALL/RET.
 * If your VM already stores fp/lsp differently, adapt these helpers.
 */
typedef struct {
    int32_t fp;       // frame base index
    int32_t lsp;      // locals stack pointer to restore
    int32_t ret_ip;   // return instruction pointer
} CVMFrame;

#endif
