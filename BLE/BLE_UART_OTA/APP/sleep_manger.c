//  @brief 休眠管理模块 实现rtc唤醒和串口唤醒功能 活动超时时间为1.5s
#include "CONFIG.h"
#include "HAL.h"
#include "peripheral.h"
#include "sleep_manger.h"
/************************** 宏定义 **************************/
#define APP_WAKEUP_CMD        0x01        // APP唤醒指令
#define SLEEP_MGR_TASK_ID     0           // 休眠管理任务ID
#define SLEEP_MGR_PROCESS_EVT 0x0001      // 休眠管理处理事件

// 定义32KHz RTC的tick时间间隔为1/32768秒，即30.517μs
#define RTC_TICK_US 30.517f
// 转换毫秒到RTC tick数的宏（四舍五入）
#define RTC_MS_TO_TICKS(ms)  ((uint32_t)((ms) * 1000 / RTC_TICK_US + 0.5))
// 1500ms对应的RTC tick数约为 1500*1000/30.517 ≈ 49152 tick
#define SLEEP_TIMEOUT_TICKS RTC_MS_TO_TICKS(1500)

static volatile BOOL app_wakeup_trigger = FALSE; // APP已唤醒标志
static volatile uint32_t activity_timer = 0; // 活动定时器TMOS ticks值
static uint8_t SleepMgr_TaskID = INVALID_TASK_ID; // 休眠管理任务ID

/************************** 函数声明 **************************/
static uint16_t SleepMgr_ProcessEvent(uint8_t task_id, uint16_t events);
extern volatile uint32_t GPIOTigFlag;
extern uint32_t SYS_GetClockValue(void);

void reset_activity_timer(void)
{
    // 记录最后一次活动的当前TMOS时间值
    activity_timer = SYS_GetClockValue();
}

#if 1
__INTERRUPT
__HIGH_CODE
void GPIOA_IRQHandler(void)
{
    tmos_start_task(SleepMgr_TaskID, SLEEP_MGR_PROCESS_EVT, 160); // 100ms检查一次
    GPIOTigFlag = 1;
    GPIOA_ClearITFlagBit(GPIO_Pin_4);
}
#endif

/**
 * @brief 休眠控制初始化 注册RTC+BLE回调+UART3+GPIO中断处理
 */
void WakeupCtrl_Init(void)
{
#if(defined(HAL_SLEEP)) && (HAL_SLEEP == TRUE)
    // 注册休眠管理任务
    SleepMgr_TaskID = TMOS_ProcessEventRegister(SleepMgr_ProcessEvent);
    
    // 启动周期性检查任务
    // tmos_start_task(SleepMgr_TaskID, SLEEP_MGR_PROCESS_EVT, 160); // 100ms检查一次
    
    PRINT("Wakeup control init success, wait sleep...\r\n");
#endif
}

/**
 * @brief 休眠管理任务事件处理函数
 */
static uint16_t SleepMgr_ProcessEvent(uint8_t task_id, uint16_t events)
{
    if (events & SLEEP_MGR_PROCESS_EVT) 
    {
        #if(defined(HAL_SLEEP)) && (HAL_SLEEP == TRUE)
        // 休眠中断逻辑修改
        if(FLAG && GPIOTigFlag)
        {
            // 获取稳定的TMOS时间，替换原逻辑中的RTC_GetCurrentTick改为SYS_GetClockValue
            uint32_t current_ticks = SYS_GetClockValue();
            // 计算时间差（考虑32位溢出）
            uint32_t tick_diff = (current_ticks > activity_timer) ? 
            (current_ticks - activity_timer) : 
            (0xFFFFFFFF - activity_timer + current_ticks + 1);

            // 判断：数值大于1500ms对应RTC tick且未发生溢出错误
            if(tick_diff > SLEEP_TIMEOUT_TICKS && tick_diff < 0x80000000)
            {
                FLAG= 0 ;
                GPIOTigFlag = 0;
                reset_activity_timer();
                // 打印日志
                PRINT("No activity for 1500ms, enter sleep again...\r\n");
            }
            // 重新启动任务，每100ms检查一次
            tmos_start_task(SleepMgr_TaskID, SLEEP_MGR_PROCESS_EVT, 160);
        }
        
        return (events ^ SLEEP_MGR_PROCESS_EVT);
        #endif

    }
    
    // 丢弃未知事件
    return 0;
}

void WakeupCtrl_Check(void)
{
    // 空函数，保持接口兼容性
}