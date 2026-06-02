#ifndef __SLEEP_MANAGER_H
#define __SLEEP_MANAGER_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "CONFIG.h"
#include "HAL.h"

/* 唤醒指令定义 */
#define APP_WAKEUP_CMD    0x01  // APP发送的唤醒指令
/* 函数声明 */
extern void WakeupCtrl_Init(void);    // 初始化唤醒控制（RTC+BLE回调）
extern void WakeupCtrl_Check(void);

#ifdef __cplusplus
}
#endif

#endif