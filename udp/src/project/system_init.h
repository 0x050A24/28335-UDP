#ifndef PROJECT_SYSTEM_INIT_H
#define PROJECT_SYSTEM_INIT_H

#include "src/common/common_status.h"

/* Responsibility: initialize drivers in dependency order and enable global interrupts. */
common_status_t system_init(void);
void system_enable_interrupts(void);
void system_fault_handler(void);

#endif /* PROJECT_SYSTEM_INIT_H */
