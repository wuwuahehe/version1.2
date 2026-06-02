/********************************** (C) COPYRIGHT *******************************
* File Name          : central.c
* Author             : WCH
* Version            : V1.3
* Date               : 2024/05/20
* Description        : 主机例程，主动扫描周围设备，连接至给定的从机设备地址，
* 寻找自定义服务及特征，执行读写命令，需与从机例程配合使用。
* 修改版功能：
* 1. 上电检测绑定记录，若有绑定则仅扫描白名单设备，实现一对一死绑。
* 2. KEY1: 向从机发送控制数据 (0x88)。
* 3. KEY2: 强制清除白名单、擦除配对记录，恢复全频道扫描，允许连接新设备。
*******************************************************************************/

/*********************************************************************
 * INCLUDES
 */
#include "CONFIG.h"
#include "gattprofile.h"
#include "central.h"
#if(defined HAL_KEY) && (HAL_KEY == TRUE)
#include "KEY.h"
#endif

/*********************************************************************
 * MACROS
 */

// Length of bd addr as a string
#define B_ADDR_STR_LEN                      15

// 最大缓存匹配设备数
#define MAX_MATCHED_DEVICES                 10

// 目标设备广播名（与从机广播名一致）
#define TARGET_DEVICE_NAME                  "CH592"

/*********************************************************************
 * CONSTANTS
 */
// Maximum number of scan responses
#define DEFAULT_MAX_SCAN_RES                10

// Scan duration in 0.625ms
#define DEFAULT_SCAN_DURATION               2400

// Connection min interval in 1.25ms
#define DEFAULT_MIN_CONNECTION_INTERVAL     20

// Connection max interval in 1.25ms
#define DEFAULT_MAX_CONNECTION_INTERVAL     100

// Connection supervision timeout in 10ms
#define DEFAULT_CONNECTION_TIMEOUT          100

// Discovey mode (limited, general, all)
#define DEFAULT_DISCOVERY_MODE              DEVDISC_MODE_ALL

// TRUE to use active scan
#define DEFAULT_DISCOVERY_ACTIVE_SCAN       TRUE

// Default read RSSI period in 0.625ms
#define DEFAULT_RSSI_PERIOD                 2400

// Minimum connection interval (units of 1.25ms)
#define DEFAULT_UPDATE_MIN_CONN_INTERVAL    20

// Maximum connection interval (units of 1.25ms)
#define DEFAULT_UPDATE_MAX_CONN_INTERVAL    100

// Slave latency to use parameter update
#define DEFAULT_UPDATE_SLAVE_LATENCY        0

// Supervision timeout value (units of 10ms)
#define DEFAULT_UPDATE_CONN_TIMEOUT         600

// Default passcode
#define DEFAULT_PASSCODE                    0

// 主动发起配对（极其重要，保证连接后立刻配对）
#define DEFAULT_PAIRING_MODE                GAPBOND_PAIRING_MODE_INITIATE

// Default MITM mode (TRUE to require passcode or OOB when pairing)
#define DEFAULT_MITM_MODE                   TRUE

// Default bonding mode, TRUE to bond, max bonding 6 devices
#define DEFAULT_BONDING_MODE                TRUE

// Default GAP bonding I/O capabilities
#define DEFAULT_IO_CAPABILITIES             GAPBOND_IO_CAP_NO_INPUT_NO_OUTPUT

// Default service discovery timer delay in 0.625ms
#define DEFAULT_SVC_DISCOVERY_DELAY         1600

// Default parameter update delay in 0.625ms
#define DEFAULT_PARAM_UPDATE_DELAY          3200

// Default phy update delay in 0.625ms
#define DEFAULT_PHY_UPDATE_DELAY            2400

// Establish link timeout in 0.625ms
#define ESTABLISH_LINK_TIMEOUT              3200

// 自定义 TMOS 事件
#define START_KEY_TX_EVT                    0x0040  // 发送数据事件
#define CLEAR_BOND_EVT                      0x0080  // 解绑清空白名单事件

// Application states
enum
{
    BLE_STATE_IDLE,
    BLE_STATE_CONNECTING,
    BLE_STATE_CONNECTED,
    BLE_STATE_DISCONNECTING
};

// Discovery states
enum
{
    BLE_DISC_STATE_IDLE, // Idle
    BLE_DISC_STATE_SVC,  // Service discovery
    BLE_DISC_STATE_CHAR, // Characteristic discovery
    BLE_DISC_STATE_CCCD  // client characteristic configuration discovery
};

/*********************************************************************
 * GLOBAL VARIABLES
 */

/*********************************************************************
 * EXTERNAL VARIABLES
 */

/*********************************************************************
 * EXTERNAL FUNCTIONS
 */

/*********************************************************************
 * LOCAL VARIABLES
 */

// Task ID for internal task/event processing
static uint8_t centralTaskId;

// Number of scan results
static uint8_t centralScanRes;

// Scan result list
static gapDevRec_t centralDevList[DEFAULT_MAX_SCAN_RES];

// RSSI polling state
static uint8_t centralRssi = TRUE;

// Parameter update state
static uint8_t centralParamUpdate = TRUE;

// Phy update state
static uint8_t centralPhyUpdate = TRUE;

// Connection handle of current connection
static uint16_t centralConnHandle = GAP_CONNHANDLE_INIT;

// Application state
static uint8_t centralState = BLE_STATE_IDLE;

// Discovery state
static uint8_t centralDiscState = BLE_DISC_STATE_IDLE;

// Discovered service start and end handle
static uint16_t centralSvcStartHdl = 0;
static uint16_t centralSvcEndHdl = 0;

// Discovered characteristic handle
static uint16_t centralCharHdl = 0;

// Discovered Client Characteristic Configuration handle
static uint16_t centralCCCDHdl = 0;

// GATT read/write procedure state
static uint8_t centralProcedureInProgress = FALSE;

// 动态白名单开关标志
static uint8_t centralUseWhitelist = FALSE;

// 匹配设备缓存结构
typedef struct {
    uint8_t addr[B_ADDR_LEN];
    uint8_t addrType;
    int8_t  rssi;
} matchedDevice_t;

static matchedDevice_t matchedDevices[MAX_MATCHED_DEVICES];
static uint8_t matchedCount = 0;

// 扫描重试计数
static uint8_t scanRetryCount = 0;

/*********************************************************************
 * LOCAL FUNCTIONS
 */
static void centralProcessGATTMsg(gattMsgEvent_t *pMsg);
static void centralRssiCB(uint16_t connHandle, int8_t rssi);
static void centralEventCB(gapRoleEvent_t *pEvent);
static void centralHciMTUChangeCB(uint16_t connHandle, uint16_t maxTxOctets, uint16_t maxRxOctets);
static void centralPasscodeCB(uint8_t *deviceAddr, uint16_t connectionHandle,
                              uint8_t uiInputs, uint8_t uiOutputs);
static void centralPairStateCB(uint16_t connHandle, uint8_t state, uint8_t status);
static void central_ProcessTMOSMsg(tmos_event_hdr_t *pMsg);
static void centralGATTDiscoveryEvent(gattMsgEvent_t *pMsg);
static void centralStartDiscovery(void);
static void centralAddDeviceInfo(uint8_t *pAddr, uint8_t addrType);
static uint8_t isNameMatched(uint8_t *pData, uint8_t dataLen);
static void addMatchedDevice(uint8_t *addr, uint8_t addrType, int8_t rssi);
#if(defined HAL_KEY) && (HAL_KEY == TRUE)
static void centralKeyCallback(uint8_t keys);
#endif

/*********************************************************************
 * PROFILE CALLBACKS
 */

// GAP Role Callbacks
static gapCentralRoleCB_t centralRoleCB = {
    centralRssiCB,        // RSSI callback
    centralEventCB,       // Event callback
    centralHciMTUChangeCB // MTU change callback
};

// Bond Manager Callbacks
static gapBondCBs_t centralBondCB = {
    centralPasscodeCB,
    centralPairStateCB
};

/*********************************************************************
 * PUBLIC FUNCTIONS
 */

void Central_Init()
{
    centralTaskId = TMOS_ProcessEventRegister(Central_ProcessEvent);

    // Setup GAP
    GAP_SetParamValue(TGAP_DISC_SCAN, DEFAULT_SCAN_DURATION);
    GAP_SetParamValue(TGAP_CONN_EST_INT_MIN, DEFAULT_MIN_CONNECTION_INTERVAL);
    GAP_SetParamValue(TGAP_CONN_EST_INT_MAX, DEFAULT_MAX_CONNECTION_INTERVAL);
    GAP_SetParamValue(TGAP_CONN_EST_SUPERV_TIMEOUT, DEFAULT_CONNECTION_TIMEOUT);

    // Setup the GAP Bond Manager
    {
        uint32_t passkey = DEFAULT_PASSCODE;
        uint8_t  pairMode = DEFAULT_PAIRING_MODE;
        uint8_t  mitm = DEFAULT_MITM_MODE;
        uint8_t  ioCap = DEFAULT_IO_CAPABILITIES;
        uint8_t  bonding = DEFAULT_BONDING_MODE;

        GAPBondMgr_SetParameter(GAPBOND_CENT_DEFAULT_PASSCODE, sizeof(uint32_t), &passkey);
        GAPBondMgr_SetParameter(GAPBOND_CENT_PAIRING_MODE, sizeof(uint8_t), &pairMode);
        GAPBondMgr_SetParameter(GAPBOND_CENT_MITM_PROTECTION, sizeof(uint8_t), &mitm);
        GAPBondMgr_SetParameter(GAPBOND_CENT_IO_CAPABILITIES, sizeof(uint8_t), &ioCap);
        GAPBondMgr_SetParameter(GAPBOND_CENT_BONDING_ENABLED, sizeof(uint8_t), &bonding);
    }
    
    // 初始化 GATT Client
    GATT_InitClient();
    GATT_RegisterForInd(centralTaskId);
    
    // 按键初始化
#if(defined HAL_KEY) && (HAL_KEY == TRUE)
    HAL_KeyInit();
    HalKeyConfig(centralKeyCallback);
#endif

    // =============== 核心修改区域：自动同步白名单与判定 ===============
    uint8_t syncWL = TRUE;
    // 强制开启同步，这样只要一配对成功，底层自动将其塞入物理白名单中
    GAPBondMgr_SetParameter(GAPBOND_AUTO_SYNC_WL, sizeof(uint8_t), &syncWL);
    GAPBondMgr_SetParameter(GAPBOND_AUTO_SYNC_RL, sizeof(uint8_t), &syncWL);

    uint8_t bond_cnt = 0;
    GAPBondMgr_GetParameter(GAPBOND_BOND_COUNT, &bond_cnt);
    if(bond_cnt > 0)
    {
        centralUseWhitelist = TRUE; // 存在绑定，只扫描白名单
        PRINT("Central INIT: Bond Count = %d. Whitelist Scanning Enabled!\n", bond_cnt);
    }
    else
    {
        centralUseWhitelist = FALSE; // 无绑定记录，开放扫描
        PRINT("Central INIT: No Bonds. Open Scanning Enabled!\n");
    }
    // =================================================================

    // Setup a delayed profile startup
    tmos_set_event(centralTaskId, START_DEVICE_EVT);
}

uint16_t Central_ProcessEvent(uint8_t task_id, uint16_t events)
{
    if(events & SYS_EVENT_MSG)
    {
        uint8_t *pMsg;

        if((pMsg = tmos_msg_receive(centralTaskId)) != NULL)
        {
            central_ProcessTMOSMsg((tmos_event_hdr_t *)pMsg);
            tmos_msg_deallocate(pMsg);
        }
        return (events ^ SYS_EVENT_MSG);
    }

    if(events & START_DEVICE_EVT)
    {
        GAPRole_CentralStartDevice(centralTaskId, &centralBondCB, &centralRoleCB);
        return (events ^ START_DEVICE_EVT);
    }

    if(events & ESTABLISH_LINK_TIMEOUT_EVT)
    {
        GAPRole_TerminateLink(INVALID_CONNHANDLE);
        return (events ^ ESTABLISH_LINK_TIMEOUT_EVT);
    }

    if(events & START_SVC_DISCOVERY_EVT)
    {
        centralStartDiscovery();
        return (events ^ START_SVC_DISCOVERY_EVT);
    }

    if(events & START_PARAM_UPDATE_EVT)
    {
        GAPRole_UpdateLink(centralConnHandle, DEFAULT_UPDATE_MIN_CONN_INTERVAL,
                           DEFAULT_UPDATE_MAX_CONN_INTERVAL, DEFAULT_UPDATE_SLAVE_LATENCY,
                           DEFAULT_UPDATE_CONN_TIMEOUT);
        return (events ^ START_PARAM_UPDATE_EVT);
    }

    if(events & START_PHY_UPDATE_EVT)
    {
        GAPRole_UpdatePHY(centralConnHandle, 0, GAP_PHY_BIT_LE_2M, GAP_PHY_BIT_LE_2M, 0);
        return (events ^ START_PHY_UPDATE_EVT);
    }

    // =============== 新增核心修改：处理按键发送数据 ===============
    if(events & START_KEY_TX_EVT)
    {
        if(centralState == BLE_STATE_CONNECTED && centralProcedureInProgress == FALSE && centralCharHdl != 0)
        {
            attWriteReq_t req;
            req.cmd = FALSE;
            req.sig = FALSE;
            req.handle = centralCharHdl;
            req.len = 1;
            req.pValue = GATT_bm_alloc(centralConnHandle, ATT_WRITE_REQ, req.len, NULL, 0);
            if(req.pValue != NULL)
            {
                *req.pValue = 0x88; // 示例指令：按键按下向从机发送 0x88 

                if(GATT_WriteCharValue(centralConnHandle, &req, centralTaskId) == SUCCESS)
                {
                    centralProcedureInProgress = TRUE;
                    PRINT("Button Triggered! Sent Data 0x88 to Peripheral.\n");
                }
                else
                {
                    GATT_bm_free((gattMsg_t *)&req, ATT_WRITE_REQ);
                }
            }
        }
        return (events ^ START_KEY_TX_EVT);
    }

    // =============== 新增核心修改：强行清除白名单与解绑 ===============
    if(events & CLEAR_BOND_EVT)
    {
        PRINT("---- Central: Clearing All Bonds and Whitelist ----\n");
        // 1. 擦除配对与物理白名单记录
        GAPBondMgr_SetParameter(GAPBOND_ERASE_ALLBONDS, 0, NULL);
        LL_ClearWhiteList();
        
        // 2. 将后续扫描模式改回开放式（非白名单）
        centralUseWhitelist = FALSE;
        
        if(centralState == BLE_STATE_CONNECTED)
        {
            // 如果处于连接状态，直接踢掉，断开后会在 GAP_LINK_TERMINATED_EVENT 重新发起开放扫描
            GAPRole_TerminateLink(centralConnHandle);
        }
        else
        {
            // 如果没连接，先取消正在进行的扫描
            GAPRole_CentralCancelDiscovery();
            // 在这里主动清零变量，之后取消事件 GAP_DEVICE_DISCOVERY_EVENT 会自动利用新的 centralUseWhitelist=FALSE 重新开启扫描
            matchedCount = 0;
            scanRetryCount = 0;
        }
        return (events ^ CLEAR_BOND_EVT);
    }

    if(events & START_READ_RSSI_EVT)
    {
        GAPRole_ReadRssiCmd(centralConnHandle);
        tmos_start_task(centralTaskId, START_READ_RSSI_EVT, DEFAULT_RSSI_PERIOD);
        return (events ^ START_READ_RSSI_EVT);
    }

    return 0;
}

static void central_ProcessTMOSMsg(tmos_event_hdr_t *pMsg)
{
    switch(pMsg->event)
    {
        case GATT_MSG_EVENT:
            centralProcessGATTMsg((gattMsgEvent_t *)pMsg);
            break;
    }
}

static void centralProcessGATTMsg(gattMsgEvent_t *pMsg)
{
    if(centralState != BLE_STATE_CONNECTED)
    {
        GATT_bm_free(&pMsg->msg, pMsg->method);
        return;
    }

    if((pMsg->method == ATT_EXCHANGE_MTU_RSP) ||
       ((pMsg->method == ATT_ERROR_RSP) && (pMsg->msg.errorRsp.reqOpcode == ATT_EXCHANGE_MTU_REQ)))
    {
        centralProcedureInProgress = FALSE;
    }
    
    if((pMsg->method == ATT_READ_RSP) || ((pMsg->method == ATT_ERROR_RSP) && (pMsg->msg.errorRsp.reqOpcode == ATT_READ_REQ)))
    {
        if(pMsg->method == ATT_READ_RSP)
        {
            PRINT("Read rsp (%d bytes): ", pMsg->msg.readRsp.len);
            for(uint8_t i = 0; i < pMsg->msg.readRsp.len; i++)
                PRINT("%02X ", pMsg->msg.readRsp.pValue[i]);
            PRINT("\n");
        }
        centralProcedureInProgress = FALSE;
    }
    else if((pMsg->method == ATT_WRITE_RSP) || ((pMsg->method == ATT_ERROR_RSP) && (pMsg->msg.errorRsp.reqOpcode == ATT_WRITE_REQ)))
    {
        if(pMsg->method != ATT_ERROR_RSP)
        {
            PRINT("Write success \n");
        }
        centralProcedureInProgress = FALSE;
    }
    else if(pMsg->method == ATT_HANDLE_VALUE_NOTI)
    {
        PRINT("Receive Notification from Peripheral: 0x%02X\n", pMsg->msg.handleValueNoti.pValue[0]);
    }
    else if(centralDiscState != BLE_DISC_STATE_IDLE)
    {
        centralGATTDiscoveryEvent(pMsg);
    }
    GATT_bm_free(&pMsg->msg, pMsg->method);
}

static void centralRssiCB(uint16_t connHandle, int8_t rssi)
{
    PRINT("RSSI : -%d dB \n", -rssi);
}

static void centralHciMTUChangeCB(uint16_t connHandle, uint16_t maxTxOctets, uint16_t maxRxOctets)
{
    centralProcedureInProgress = TRUE;
}

static uint8_t isNameMatched(uint8_t *pData, uint8_t dataLen)
{
    uint8_t i = 0;
    while(i < dataLen)
    {
        uint8_t len = pData[i];
        if(len == 0) break;
        uint8_t type = pData[i+1];
        
        if(type == GAP_ADTYPE_LOCAL_NAME_COMPLETE || type == GAP_ADTYPE_LOCAL_NAME_SHORT)
        {
            uint8_t nameLen = len - 1;
            if(nameLen > 0 && i+2+nameLen <= dataLen)
            {
                uint8_t targetLen = sizeof(TARGET_DEVICE_NAME) - 1;
                if(nameLen >= targetLen && tmos_memcmp(&pData[i+2], TARGET_DEVICE_NAME, targetLen) == 0)
                {
                    return 1;
                }
            }
        }
        i += (len + 1);
    }
    return 0;
}

static void addMatchedDevice(uint8_t *addr, uint8_t addrType, int8_t rssi)
{
    for(uint8_t i = 0; i < matchedCount; i++)
    {
        if(tmos_memcmp(matchedDevices[i].addr, addr, B_ADDR_LEN) == 0)
        {
            if(rssi > matchedDevices[i].rssi) matchedDevices[i].rssi = rssi;
            return;
        }
    }

    if(matchedCount < MAX_MATCHED_DEVICES)
    {
        tmos_memcpy(matchedDevices[matchedCount].addr, addr, B_ADDR_LEN);
        matchedDevices[matchedCount].addrType = addrType;
        matchedDevices[matchedCount].rssi = rssi;
        matchedCount++;
        return;
    }

    uint8_t weakestIdx = 0;
    int8_t weakestRssi = matchedDevices[0].rssi;
    for(uint8_t i = 1; i < matchedCount; i++)
    {
        if(matchedDevices[i].rssi < weakestRssi)
        {
            weakestRssi = matchedDevices[i].rssi;
            weakestIdx = i;
        }
    }
    if(rssi > weakestRssi)
    {
        tmos_memcpy(matchedDevices[weakestIdx].addr, addr, B_ADDR_LEN);
        matchedDevices[weakestIdx].addrType = addrType;
        matchedDevices[weakestIdx].rssi = rssi;
    }
}

#if(defined HAL_KEY) && (HAL_KEY == TRUE)
static void centralKeyCallback(uint8_t keys)
{
    // 修改为我们的按键逻辑：
    // KEY_1 触发数据发送交互
    if(keys & HAL_KEY_SW_1)  
    {
        PRINT("KEY1 Pressed: Trigger Data TX\n");
        tmos_start_task(centralTaskId, START_KEY_TX_EVT, 0);
    }
    // KEY_2 触发解除绑定和白名单
    if(keys & HAL_KEY_SW_2)  
    {
        PRINT("KEY2 Pressed: Clear Whitelist and Unbond\n");
        tmos_start_task(centralTaskId, CLEAR_BOND_EVT, 0);
    }
}
#endif

static void centralEventCB(gapRoleEvent_t *pEvent)
{
    switch(pEvent->gap.opcode)
    {
        case GAP_DEVICE_INIT_DONE_EVENT:
        {
            PRINT("Discovering (Whitelist mode: %d)...\n", centralUseWhitelist);
            scanRetryCount = 0;
            GAPRole_CentralStartDiscovery(DEFAULT_DISCOVERY_MODE,
                                          DEFAULT_DISCOVERY_ACTIVE_SCAN,
                                          centralUseWhitelist); // 根据绑定状态动态使用白名单扫描
        }
        break;

        case GAP_DEVICE_INFO_EVENT:
        {
            uint8_t evtType = pEvent->deviceInfo.eventType;
            if(evtType == GAP_ADRPT_ADV_IND || evtType == GAP_ADRPT_ADV_DIRECT_IND ||
               evtType == GAP_ADRPT_ADV_SCAN_IND || evtType == GAP_ADRPT_SCAN_RSP)
            {
                if(isNameMatched(pEvent->deviceInfo.pEvtData, pEvent->deviceInfo.dataLen))
                {
                    addMatchedDevice(pEvent->deviceInfo.addr, pEvent->deviceInfo.addrType, pEvent->deviceInfo.rssi);
                }
            }
        }
        break;

        case GAP_DEVICE_DISCOVERY_EVENT:
        {
            if(matchedCount == 0)
            {
                scanRetryCount++;
                PRINT("No target device found, rescan (%d)\n", scanRetryCount);
                // 重新扫描时，保持当前的 centralUseWhitelist 状态
                GAPRole_CentralStartDiscovery(DEFAULT_DISCOVERY_MODE,
                                              DEFAULT_DISCOVERY_ACTIVE_SCAN,
                                              centralUseWhitelist); 
            }
            else
            {
                uint8_t bestIdx = 0;
                for(uint8_t i = 1; i < matchedCount; i++)
                {
                    if(matchedDevices[i].rssi > matchedDevices[bestIdx].rssi)
                        bestIdx = i;
                }
                PRINT("Best device RSSI=%d, Connecting...\n", matchedDevices[bestIdx].rssi);

                GAPRole_CentralEstablishLink(DEFAULT_LINK_HIGH_DUTY_CYCLE,
                                             FALSE, // 此处连接无需白名单，因为扫描结果已过滤
                                             matchedDevices[bestIdx].addrType,
                                             matchedDevices[bestIdx].addr);
                tmos_start_task(centralTaskId, ESTABLISH_LINK_TIMEOUT_EVT, ESTABLISH_LINK_TIMEOUT);
                matchedCount = 0; 
            }
        }
        break;

        case GAP_LINK_ESTABLISHED_EVENT:
        {
            tmos_stop_task(centralTaskId, ESTABLISH_LINK_TIMEOUT_EVT);
            if(pEvent->gap.hdr.status == SUCCESS)
            {
                centralState = BLE_STATE_CONNECTED;
                centralConnHandle = pEvent->linkCmpl.connectionHandle;
                centralProcedureInProgress = TRUE;
               
                attExchangeMTUReq_t req = { .clientRxMTU = BLE_BUFF_MAX_LEN - 4, };
                GATT_ExchangeMTU(centralConnHandle, &req, centralTaskId);

                tmos_start_task(centralTaskId, START_SVC_DISCOVERY_EVT, DEFAULT_SVC_DISCOVERY_DELAY);

                if(centralParamUpdate) tmos_start_task(centralTaskId, START_PARAM_UPDATE_EVT, DEFAULT_PARAM_UPDATE_DELAY);
                if(centralPhyUpdate) tmos_start_task(centralTaskId, START_PHY_UPDATE_EVT, DEFAULT_PHY_UPDATE_DELAY);
                if(centralRssi) tmos_start_task(centralTaskId, START_READ_RSSI_EVT, DEFAULT_RSSI_PERIOD);

                PRINT("Connected successfully...\n");
                
                // 配对一旦完成，底层管理器因为 GAPBOND_AUTO_SYNC_WL 打开，会自动将地址加进白名单中。
                // 我们在此处更新内存标记，以便断开后重连时使用。
                centralUseWhitelist = TRUE; 
            }
            else
            {
                PRINT("Connect Failed...Reason:%X\n", pEvent->gap.hdr.status);
                centralScanRes = 0;
                GAPRole_CentralStartDiscovery(DEFAULT_DISCOVERY_MODE,
                                              DEFAULT_DISCOVERY_ACTIVE_SCAN,
                                              centralUseWhitelist);
            }
        }
        break;

        case GAP_LINK_TERMINATED_EVENT:
        {
            centralState = BLE_STATE_IDLE;
            centralConnHandle = GAP_CONNHANDLE_INIT;
            centralDiscState = BLE_DISC_STATE_IDLE;
            centralCharHdl = 0;
            centralScanRes = 0;
            centralProcedureInProgress = FALSE;
            tmos_stop_task(centralTaskId, START_READ_RSSI_EVT);
            PRINT("Disconnected...Reason:%x\n", pEvent->linkTerminate.reason);
            PRINT("Discovering (Whitelist mode: %d)...\n", centralUseWhitelist);
            scanRetryCount = 0;
            GAPRole_CentralStartDiscovery(DEFAULT_DISCOVERY_MODE,
                                          DEFAULT_DISCOVERY_ACTIVE_SCAN,
                                          centralUseWhitelist);
        }
        break;

        default:
            break;
    }
}

static void centralPairStateCB(uint16_t connHandle, uint8_t state, uint8_t status)
{
    if(state == GAPBOND_PAIRING_STATE_STARTED) PRINT("Pairing started:%d\n", status);
    else if(state == GAPBOND_PAIRING_STATE_COMPLETE)
    {
        if(status == SUCCESS) PRINT("Pairing success\n");
        else PRINT("Pairing fail\n");
    }
    else if(state == GAPBOND_PAIRING_STATE_BONDED)
    {
        if(status == SUCCESS) PRINT("Bonding success. Now Whitelisted.\n");
    }
}

static void centralPasscodeCB(uint8_t *deviceAddr, uint16_t connectionHandle,
                              uint8_t uiInputs, uint8_t uiOutputs)
{
    uint32_t passcode = tmos_rand() % 1000000;
    if(uiOutputs != 0) PRINT("Passcode:%06d\n", (int)passcode);
    GAPBondMgr_PasscodeRsp(connectionHandle, SUCCESS, passcode);
}

static void centralStartDiscovery(void)
{
    uint8_t uuid[ATT_BT_UUID_SIZE] = {LO_UINT16(SIMPLEPROFILE_SERV_UUID),
                                      HI_UINT16(SIMPLEPROFILE_SERV_UUID)};
    centralSvcStartHdl = centralSvcEndHdl = centralCharHdl = 0;
    centralDiscState = BLE_DISC_STATE_SVC;
    GATT_DiscPrimaryServiceByUUID(centralConnHandle, uuid, ATT_BT_UUID_SIZE, centralTaskId);
}

static void centralGATTDiscoveryEvent(gattMsgEvent_t *pMsg)
{
    attReadByTypeReq_t req;

    if(centralDiscState == BLE_DISC_STATE_SVC)
    {
        if(pMsg->method == ATT_FIND_BY_TYPE_VALUE_RSP && pMsg->msg.findByTypeValueRsp.numInfo > 0)
        {
            centralSvcStartHdl = ATT_ATTR_HANDLE(pMsg->msg.findByTypeValueRsp.pHandlesInfo, 0);
            centralSvcEndHdl = ATT_GRP_END_HANDLE(pMsg->msg.findByTypeValueRsp.pHandlesInfo, 0);
        }
        if((pMsg->method == ATT_FIND_BY_TYPE_VALUE_RSP && pMsg->hdr.status == bleProcedureComplete) ||
           (pMsg->method == ATT_ERROR_RSP))
        {
            if(centralSvcStartHdl != 0)
            {
                centralDiscState = BLE_DISC_STATE_CHAR;
                req.startHandle = centralSvcStartHdl;
                req.endHandle = centralSvcEndHdl;
                req.type.len = ATT_BT_UUID_SIZE;
                req.type.uuid[0] = LO_UINT16(SIMPLEPROFILE_CHAR1_UUID);
                req.type.uuid[1] = HI_UINT16(SIMPLEPROFILE_CHAR1_UUID);
                GATT_ReadUsingCharUUID(centralConnHandle, &req, centralTaskId);
            }
        }
    }
    else if(centralDiscState == BLE_DISC_STATE_CHAR)
    {
        if(pMsg->method == ATT_READ_BY_TYPE_RSP && pMsg->msg.readByTypeRsp.numPairs > 0)
        {
            centralCharHdl = BUILD_UINT16(pMsg->msg.readByTypeRsp.pDataList[0], pMsg->msg.readByTypeRsp.pDataList[1]);
            PRINT("Found Characteristic 1 handle : %x. Ready for Key Action.\n", centralCharHdl);
            // 移除了原本的定时循环自动读写，留给按键触发控制
        }
        if((pMsg->method == ATT_READ_BY_TYPE_RSP && pMsg->hdr.status == bleProcedureComplete) ||
           (pMsg->method == ATT_ERROR_RSP))
        {
            centralDiscState = BLE_DISC_STATE_CCCD;
            req.startHandle = centralSvcStartHdl;
            req.endHandle = centralSvcEndHdl;
            req.type.len = ATT_BT_UUID_SIZE;
            req.type.uuid[0] = LO_UINT16(GATT_CLIENT_CHAR_CFG_UUID);
            req.type.uuid[1] = HI_UINT16(GATT_CLIENT_CHAR_CFG_UUID);
            GATT_ReadUsingCharUUID(centralConnHandle, &req, centralTaskId);
        }
    }
    else if(centralDiscState == BLE_DISC_STATE_CCCD)
    {
        if(pMsg->method == ATT_READ_BY_TYPE_RSP && pMsg->msg.readByTypeRsp.numPairs > 0)
        {
            centralCCCDHdl = BUILD_UINT16(pMsg->msg.readByTypeRsp.pDataList[0], pMsg->msg.readByTypeRsp.pDataList[1]);
            centralProcedureInProgress = FALSE;
            
            // 写入使能通知，以便能接收从机的数据回传
            attWriteReq_t writeReq;
            writeReq.cmd = FALSE;
            writeReq.sig = FALSE;
            writeReq.handle = centralCCCDHdl;
            writeReq.len = 2;
            writeReq.pValue = GATT_bm_alloc(centralConnHandle, ATT_WRITE_REQ, writeReq.len, NULL, 0);
            if(writeReq.pValue != NULL)
            {
                writeReq.pValue[0] = 1;
                writeReq.pValue[1] = 0;
                GATT_WriteCharValue(centralConnHandle, &writeReq, centralTaskId);
            }
        }
        centralDiscState = BLE_DISC_STATE_IDLE;
    }
}

static void centralAddDeviceInfo(uint8_t *pAddr, uint8_t addrType) { /* 留空或保留原本实现 */ }

/************************ endfile @ central **************************/