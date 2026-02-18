#ifndef CVM_DISPATCHER_H
#define CVM_DISPATCHER_H

#include "vm.h"

typedef void (*cvm_op_handler)(VM *vm);

cvm_op_handler *cvm_dispatch_table(void);

#endif
