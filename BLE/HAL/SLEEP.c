/********************************** (C) COPYRIGHT *******************************
 * File Name          : SLEEP.c
 * Author             : WCH
 * Version            : V1.2
 * Date               : 2022/01/18
 * Description        : 睡眠配置及其初始化
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

/******************************************************************************/
/* 头文件包含 */
#include "HAL.h"
#include "peripheral.h"
extern void reset_activity_timer(void);
volatile uint32_t GPIOTigFlag = 0;



/*******************************************************************************
 * @fn          CH59x_LowPower
 *
 * @brief       启动睡眠
 *
 * @param   time    - 唤醒的时间点（RTC绝对值）
 *
 * @return      state.
 */
uint32_t CH59x_LowPower(uint32_t time)
{
#if(defined(HAL_SLEEP)) && (HAL_SLEEP == TRUE)
    volatile uint32_t i;
    uint32_t time_sleep, time_curr;
    unsigned long irq_status;
    
    // ========== 1. 业务前置判断（新增：参考CH58X的FLAG逻辑） ==========
    if(FLAG == 1) 
    {  // 等待接收数据，不进入睡眠
        #if(DEBUG == Debug_UART1)
        //printf(".                              ");
        #endif
        return 0;
    }

    // ========== 2. 提前唤醒偏移（保留CH59x核心逻辑） ==========
    if (time <= WAKE_UP_RTC_MAX_TIME) 
    {
        time = time + (RTC_MAX_COUNT - WAKE_UP_RTC_MAX_TIME);
    } else 
    {
        time = time - WAKE_UP_RTC_MAX_TIME;
    }

    // ========== 3. 全局中断保护 + 睡眠时间计算（保留CH59x核心逻辑） ==========
    SYS_DisableAllIrq(&irq_status); // 关闭所有中断
    time_curr = RTC_GetCycle32k();  // 获取当前RTC计数值
    
    // 计算实际睡眠时间（处理RTC溢出）
    if (time < time_curr) {
        time_sleep = time + (RTC_MAX_COUNT - time_curr);
    } else {
        time_sleep = time - time_curr;
    }
    
    // 校验睡眠时间合法性（最小/最大阈值）
    if ((time_sleep < SLEEP_RTC_MIN_TIME) || 
        (time_sleep > SLEEP_RTC_MAX_TIME)) {
        SYS_RecoverIrq(irq_status);
        return 2; // 睡眠时间不合法，不睡眠
    }

    // ========== 4. 配置GPIO唤醒源（新增核心逻辑） ==========
    GPIOA_ModeCfg(GPIO_Pin_4 , GPIO_ModeIN_PU);
    GPIOA_ITModeCfg(GPIO_Pin_4 , GPIO_ITMode_FallEdge); // 低电平唤醒
    PFIC_EnableIRQ(GPIO_A_IRQn);
    PWR_PeriphWakeUpCfg(ENABLE, RB_SLP_GPIO_WAKE, Long_Delay); // 启用GPIO唤醒

    // ========== 5. 设置RTC唤醒时间 + 恢复中断（保留CH59x逻辑） ==========
    RTC_SetTignTime(time);
    GPIOTigFlag = 0;
    SYS_RecoverIrq(irq_status);

    // ========== 6. 等待串口打印完成（保留通用逻辑） ==========
  #if(DEBUG == Debug_UART1)
    while((R8_UART1_LSR & RB_LSR_TX_ALL_EMP) == 0)
    {
        __nop();
    }
  #endif

    // ========== 7. 进入Sleep模式 + 唤醒后分支处理（融合CH59x+CH58X逻辑） ==========
    if(!RTCTigFlag && !GPIOTigFlag) // RTC未触发，进入睡眠
    {
        // 进入深度睡眠（保留CH59x的电源配置）
        LowPower_Sleep(RB_PWR_RAM2K | RB_PWR_RAM24K | RB_PWR_EXTEND | RB_XT_PRE_EN );
        
        // 恢复HSE晶振额定电流（保留CH59x核心逻辑）
        HSECFG_Current(HSE_RCur_100);

        // ========== 8. 唤醒源分支处理（新增核心逻辑） ==========
        //  // 场景1：双唤醒源（RTC+GPIO同时触发）→ 优先GPIO，兼顾RTC
        // if(RTCTigFlag && GPIOTigFlag)
        // {
        //     // 第一步：优先处理GPIO唤醒的业务逻辑
        //     FLAG = 1;                          // 标记需处理业务
        //     GPIOTigFlag = 1;                   // 清零GPIO标志
        //     // 关闭GPIO唤醒源（避免重复触发）
        //     PFIC_DisableIRQ(GPIO_A_IRQn);
        //     PWR_PeriphWakeUpCfg(DISABLE, RB_SLP_GPIO_WAKE, Long_Delay);
        //     // 初始化串口3（GPIO唤醒后需接收数据）
        //     GPIOA_SetBits(bTXD3);
        //     GPIOA_ModeCfg(bTXD3, GPIO_ModeOut_PP_5mA);
        //     GPIOA_ModeCfg(bRXD3, GPIO_ModeIN_PU);
        //     UART3_DefInit();
        //     UART3_ByteTrigCfg(UART_7BYTE_TRIG);
        //     UART3_INTCfg(ENABLE, RB_IER_RECV_RDY | RB_IER_LINE_STAT);
        //     PFIC_EnableIRQ(UART3_IRQn);
        //     reset_activity_timer();            // 重置活动计时

        //     // // 第二步：兼顾RTC定时（仅延长，不破坏原有逻辑）
        //     // time += WAKE_UP_RTC_MAX_TIME;
        //     // if(time > RTC_MAX_COUNT)
        //     // {
        //     //     time -= RTC_MAX_COUNT;
        //     // }
        //     // RTC_SetTignTime(time);             // 更新RTC唤醒时间
        //     // LowPower_Idle();                   // 浅睡眠等晶振稳定
        // }
        // else if(RTCTigFlag) 
        // {   // 分支1：RTC唤醒
        //     // 延长下一次RTC唤醒时间（参考CH58X逻辑，避免频繁睡眠）
        //     // time += WAKE_UP_RTC_MAX_TIME;
        //     // if(time > RTC_MAX_COUNT) 
        //     // { 
        //     //     // 替换原0xA8C00000为通用宏
        //     //     time -= RTC_MAX_COUNT;
        //     // }
        //     // RTC_SetTignTime(time);
        //     // LowPower_Idle(); // 浅睡眠等待晶振稳定
        //     //__nop();
        // }
        // else
        if(GPIOTigFlag)
        {  
            // 分支2：GPIO唤醒
            FLAG = 1; // 标记唤醒后需处理业务
            // GPIOTigFlag = 1;
            // 关闭GPIO唤醒源（避免重复触发）
            PFIC_DisableIRQ(GPIO_A_IRQn);
            PWR_PeriphWakeUpCfg(DISABLE, RB_SLP_GPIO_WAKE, Long_Delay);

            // 【可选】GPIO唤醒后初始化串口3（参考CH58X逻辑，按需保留）
            GPIOA_SetBits(bTXD3);
            GPIOA_ModeCfg(bTXD3, GPIO_ModeOut_PP_5mA);
            GPIOA_ModeCfg(bRXD3, GPIO_ModeIN_PU);
            UART3_DefInit();
            // 串口3中断配置
            UART3_ByteTrigCfg(UART_7BYTE_TRIG);
            UART3_INTCfg(ENABLE, RB_IER_RECV_RDY | RB_IER_LINE_STAT);
            PFIC_EnableIRQ(UART3_IRQn);
            // printf("137");
            reset_activity_timer();
        }

        // ========== 9. RTC计数等待（保留CH59x鲁棒性设计） ==========
        i = RTC_GetCycle32k();
        while(i == RTC_GetCycle32k()); // 等待RTC计数更新，确保时序稳定

        return 0; // 正常睡眠并唤醒
        }
        else 
        { // RTCTigFlag已置位，未进入睡眠
            return 3;
        }
#endif
    return 0;
}


/*******************************************************************************
 * @fn      HAL_SleepInit
 *
 * @brief   配置睡眠唤醒的方式   - RTC唤醒，触发模式
 *
 * @param   None.
 *
 * @return  None.
 */
void HAL_SleepInit(void)
{
#if(defined(HAL_SLEEP)) && (HAL_SLEEP == TRUE)
    sys_safe_access_enable();
    R8_SLP_WAKE_CTRL |= RB_SLP_RTC_WAKE; // RTC唤醒
    sys_safe_access_disable();
    sys_safe_access_enable();
    R8_RTC_MODE_CTRL |= RB_RTC_TRIG_EN;  // 触发模式
    sys_safe_access_disable();
    PFIC_EnableIRQ(RTC_IRQn);
#endif
}
