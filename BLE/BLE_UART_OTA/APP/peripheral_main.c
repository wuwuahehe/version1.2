/********************************** (C) COPYRIGHT *******************************
 * File Name          : main.c
 * Author             : WCH
 * Version            : V1.1
 * Date               : 2020/08/06
 * Description        : 外设从机应用主函数及任务系统初始化
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

/******************************************************************************/
/* 头文件包含 */
#include "CONFIG.h"
#include "HAL.h"
#include "peripheral.h"
#include "sleep_manger.h"
/*********************************************************************
 * GLOBAL TYPEDEFS
 */
__attribute__((aligned(4))) uint32_t MEM_BUF[BLE_MEMHEAP_SIZE / 4];//蓝牙协议栈使用的空间，6k，4是因为uint32_t

#if(defined(BLE_MAC)) && (BLE_MAC == TRUE)
const uint8_t  MacAddr[6] = {0x84, 0xC2, 0xE4, 0x03, 0x02, 0x02};//自定义mac地址
#endif

/* 用于APP判断文件有效性 */
const uint32_t Address = 0xFFFFFFFF;

__attribute__((aligned(4))) uint32_t Image_Flag __attribute__((section(".ImageFlag"))) = (uint32_t)&Address;

extern void app_uart_process(void);
extern void app_uart_init(void);

/*******************************************************************************
 * Function Name  : Main_Circulation
 * Description    : 主循环
 * Input          : None
 * Output         : None
 * Return         : None
 *******************************************************************************/
__HIGH_CODE
__attribute__((noinline))
void Main_Circulation()
{
    while(1)
    {
        // WakeupCtrl_Check();
        TMOS_SystemProcess();
        app_uart_process();
    }
}

/*******************************************************************************
 * Function Name  : main
 * Description    : 主函数
 * Input          : None
 * Output         : None
 * Return         : None
 *******************************************************************************/
int main(void)
{
    // PRINT("main\n");
#if(defined(DCDC_ENABLE)) && (DCDC_ENABLE == TRUE)
    PWR_DCDCCfg(ENABLE); //电源管理：DCDC 升压 / 降压使能（可选，节能核心）
#endif
    SetSysClock(CLK_SOURCE_PLL_60MHz);
#if(defined(HAL_SLEEP)) && (HAL_SLEEP == TRUE)
    GPIOA_ModeCfg(GPIO_Pin_All, GPIO_ModeIN_PU);//当启用低功耗模式（HAL_SLEEP=TRUE）时，将 GPIOA、GPIOB 所有引脚配置为 “上拉输入模式”。
    GPIOB_ModeCfg(GPIO_Pin_All, GPIO_ModeIN_PU);
#endif
#ifdef DEBUG
    GPIOA_SetBits(bTXD1);
    GPIOA_ModeCfg(bTXD1, GPIO_ModeOut_PP_5mA);
    UART1_DefInit();//当定义 DEBUG 宏时，初始化 UART1 作为调试串口，用于输出日志（如版本信息、错误提示）。
#endif
    PRINT("%s\n", VER_LIB);
    CH59x_BLEInit();//BLE 协议栈底层初始化，核心是为 BLE 运行分配内存、配置 RF 模块、绑定硬件接口（中断、Flash、低功耗）。
    HAL_Init();//CH59x 硬件抽象层（HAL）的通用初始化，通常包含：
    GAPRole_PeripheralInit();//配置 BLE 从机角色的核心参数
    Peripheral_Init();//BLE 从机应用层的完整初始化，核心是注册 GATT 服务、配置广播数据、绑定回调函数。
    app_uart_init();//初始化 “串口→BLE” 透传的物理通道，让串口能接收外设数据，或向外设发送 BLE 转发的数据。
    WakeupCtrl_Init();
    Main_Circulation();
}

/******************************** endfile @ main ******************************/
