#ifndef __STM32F10X_H
#define __STM32F10X_H

#ifdef __cplusplus
extern "C" {
#endif

#define STM32F10X_MD
#include "stm32f103xb.h"

typedef enum {ERROR = 0, SUCCESS = !ERROR} ErrorStatus;
typedef enum {DISABLE = 0, ENABLE = !DISABLE} FunctionalState;
typedef enum {RESET = 0, SET = !RESET} FlagStatus, ITStatus;
typedef enum {Bit_RESET = 0, Bit_SET = !Bit_RESET} BitAction;

#define IS_FUNCTIONAL_STATE(STATE) (((STATE) == DISABLE) || ((STATE) == ENABLE))
#define assert_param(expr) ((void)0U)

#ifdef __cplusplus
}
#endif

#endif
