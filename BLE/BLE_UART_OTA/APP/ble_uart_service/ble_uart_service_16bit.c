/********************************** (C) COPYRIGHT *******************************
 * File Name          : ble_uart_service_16bit_char.c
 * Author             : WCH
 * Version            : V1.1
 * Date               : 2022/01/19
 * Description        :
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

/*********************************************************************
 * INCLUDES
 */

#include "CONFIG.h"
#include "stdint.h"
#include "ble_uart_service.h"


/*********************************************************************
 * MACROS
 */

/*********************************************************************
 * CONSTANTS
 */

#define SERVAPP_NUM_ATTR_SUPPORTED    7

#define BLE_UART_NAME_CMD_PREFIX "NAME:"
#define BLE_UART_NAME_CMD_PREFIX_LEN 5

#define BLE_UART_OTA_CMD_PREFIX "OTA"
#define BLE_UART_OTA_CMD_PREFIX_LEN 3
#define CCCD_EXPECTED_LEN 2 // CCCD是16位值，固定2字节
#define SCAN_RSP_DATA_MAX_LEN 31
// Minimum connection interval (units of 1.25ms, 10=12.5ms)
#define DEFAULT_DESIRED_MIN_CONN_INTERVAL   8
// Maximum connection interval (units of 1.25ms, 100=125ms)
#define DEFAULT_DESIRED_MAX_CONN_INTERVAL   20
uint8_t attDeviceName[GAP_DEVICE_NAME_LEN];
// 扫描响应数据（初始化保留原结构，动态更新时重构）
static uint8_t scanRspData[SCAN_RSP_DATA_MAX_LEN] = 
{
    // 初始完整设备名段（后续动态更新）
    10,// 长度：类型(1) + 名称(9)
    GAP_ADTYPE_LOCAL_NAME_COMPLETE,
    'C', 'h', 'a', 'r', 'g', 'e', 'P', 'r', 'o',
    // 连接间隔段（固定）
    0x05,// 长度：类型(1) + 最小间隔(2) + 最大间隔(2)
    GAP_ADTYPE_SLAVE_CONN_INTERVAL_RANGE,
    LO_UINT16(DEFAULT_DESIRED_MIN_CONN_INTERVAL), // 100ms
    HI_UINT16(DEFAULT_DESIRED_MIN_CONN_INTERVAL),
    LO_UINT16(DEFAULT_DESIRED_MAX_CONN_INTERVAL), // 1s
    HI_UINT16(DEFAULT_DESIRED_MAX_CONN_INTERVAL),
    // 发射功率段（固定）
    0x02,// 长度：类型(1) + 功率值(1)
    GAP_ADTYPE_POWER_LEVEL,
    0 // 0dBm
};
// 扫描响应数据实际有效长度（关键：动态计算）
uint16_t scanRspDataLen = sizeof(scanRspData); // 初始为数组总长度

#define RAWPASS_TX_VALUE_HANDLE       5
#define RAWPASS_RX_VALUE_HANDLE       2
/*********************************************************************
 * TYPEDEFS
 */

/*********************************************************************
 * GLOBAL VARIABLES
 */
// ble_uart GATT Profile Service UUID
const uint8_t ble_uart_ServiceUUID[ATT_UUID_SIZE] =
    {0x01,0x10,0x2e,0xc7,0x8a,0x0e,0x73,0x90,0xe1,0x11,0xc2,0x08,0x60,0x27,0x00,0x00};

// Characteristic rx uuid
const uint8_t ble_uart_RxCharUUID[ATT_UUID_SIZE] =
    {0x01,0x00,0x2e,0xc7,0x8a,0x0e,0x73,0x90,0xe1,0x11,0xc2,0x08,0x60,0x27,0x00,0x00};

// Characteristic tx uuid
const uint8_t ble_uart_TxCharUUID[ATT_UUID_SIZE] =
    {0x02,0x00,0x2e,0xc7,0x8a,0x0e,0x73,0x90,0xe1,0x11,0xc2,0x08,0x60,0x27,0x00,0x00};

/*********************************************************************
 * EXTERNAL VARIABLES
 */

/*********************************************************************
 * EXTERNAL FUNCTIONS
 */

/*********************************************************************
 * LOCAL VARIABLES
 */

static ble_uart_ProfileChangeCB_t ble_uart_AppCBs = NULL;

/*********************************************************************
 * Profile Attributes - variables
 */

// Profile Service attribute
static const gattAttrType_t ble_uart_Service = {ATT_UUID_SIZE, ble_uart_ServiceUUID};

// Profile Characteristic 1 Properties
//static uint8_t ble_uart_RxCharProps = GATT_PROP_WRITE_NO_RSP| GATT_PROP_WRITE;
static uint8_t ble_uart_RxCharProps = GATT_PROP_WRITE_NO_RSP;

// Characteristic 1 Value
static uint8_t ble_uart_RxCharValue[BLE_UART_RX_BUFF_SIZE];
//static uint8_t ble_uart_RxCharValue[1];

// Simple Profile Characteristic 3 User Description
static uint8_t ble_uart_RxCharUserDesp[] = "ble_uart_RxChar\0";
// Profile Characteristic 2 Properties
//static uint8_t ble_uart_TxCharProps = GATT_PROP_NOTIFY| GATT_PROP_INDICATE;
static uint8_t ble_uart_TxCharProps = GATT_PROP_NOTIFY;

// Characteristic 2 Value
static uint8_t ble_uart_TxCharValue = 0;

// Simple Profile Characteristic 2 User Description
static gattCharCfg_t ble_uart_TxCCCD[4];

/*********************************************************************
 * Profile Attributes - Table
 */

static gattAttribute_t ble_uart_ProfileAttrTbl[] = {
    // Simple Profile Service
    {
        {ATT_BT_UUID_SIZE, primaryServiceUUID}, /* type */
        GATT_PERMIT_READ,                       /* permissions */
        0,                                      /* handle */
        (uint8_t *)&ble_uart_Service              /* pValue */
    },
    // Characteristic 1 Declaration
    {
        {ATT_BT_UUID_SIZE, characterUUID},
        GATT_PERMIT_READ,
        0,
        &ble_uart_RxCharProps},

    // Characteristic Value 1
    {
        {ATT_UUID_SIZE, ble_uart_RxCharUUID},
        GATT_PERMIT_WRITE,
        0,
        &ble_uart_RxCharValue[0]},
    // Characteristic 1 User Description
    {
        {ATT_BT_UUID_SIZE, charUserDescUUID},
        GATT_PERMIT_READ,
        0,
        ble_uart_RxCharUserDesp},
    // Characteristic 2 Declaration 
    {
        {ATT_BT_UUID_SIZE, characterUUID},
        GATT_PERMIT_READ,
        0,
        &ble_uart_TxCharProps},

    // Characteristic Value 2 实际存储 NOTIFY 数据的缓冲区这部分是特征的 “数据载体”，蓝牙设备通过这里发送 NOTIFY 数据给手机。
    {
        {ATT_UUID_SIZE, ble_uart_TxCharUUID},
        0,
        0,
        (uint8_t *)&ble_uart_TxCharValue},

    // Characteristic 2 configuration  对应可读可写 0x2902
    {
        {ATT_BT_UUID_SIZE, clientCharCfgUUID},
        GATT_PERMIT_READ | GATT_PERMIT_WRITE,
        0,
        (uint8_t *)ble_uart_TxCCCD},

};

/*********************************************************************
 * LOCAL FUNCTIONS
 */
static bStatus_t ble_uart_ReadAttrCB(uint16_t connHandle, gattAttribute_t *pAttr,
                                     uint8_t *pValue, uint16_t *pLen, uint16_t offset, uint16_t maxLen, uint8_t method);
static bStatus_t ble_uart_WriteAttrCB(uint16_t connHandle, gattAttribute_t *pAttr,
                                      uint8_t *pValue, uint16_t len, uint16_t offset, uint8_t method);

static void ble_uart_HandleConnStatusCB(uint16_t connHandle, uint8_t changeType);

/*********************************************************************
 * PROFILE CALLBACKS
 */
// Simple Profile Service Callbacks
gattServiceCBs_t ble_uart_ProfileCBs = {
    ble_uart_ReadAttrCB,  // Read callback function pointer
    ble_uart_WriteAttrCB, // Write callback function pointer
    NULL                  // Authorization callback function pointer
};

/*********************************************************************
 * PUBLIC FUNCTIONS
 */

/*********************************************************************
 * @fn      ble_uart_AddService
 *
 * @brief   Initializes the Simple Profile service by registering
 *          GATT attributes with the GATT server.
 *
 * @param   services - services to add. This is a bit map and can
 *                     contain more than one service.
 *
 * @return  Success or Failure
 */
bStatus_t ble_uart_add_service(ble_uart_ProfileChangeCB_t cb)
{
    uint8_t status = SUCCESS;

    GATTServApp_InitCharCfg(INVALID_CONNHANDLE, ble_uart_TxCCCD);//初始化 Notify 开关的状态容器（支持手机启用 / 禁用通知）
    // Register with Link DB to receive link status change callback
    linkDB_Register(ble_uart_HandleConnStatusCB);// 绑定连接状态回调（感知 BLE 连接 / 断开）

    //    ble_uart_TxCCCD.connHandle = INVALID_CONNHANDLE;
    //    ble_uart_TxCCCD.value = 0;
    // Register GATT attribute list and CBs with GATT Server App
    status = GATTServApp_RegisterService(ble_uart_ProfileAttrTbl,
                                         GATT_NUM_ATTRS(ble_uart_ProfileAttrTbl),
                                         GATT_MAX_ENCRYPT_KEY_SIZE,
                                         &ble_uart_ProfileCBs);
    if(status != SUCCESS)
        PRINT("Add ble uart service failed!\n");
    ble_uart_AppCBs = cb;

    return (status);
}

/*********************************************************************
 * @fn          ble_uart_ReadAttrCB
 *
 * @brief       Read an attribute.
 *
 * @param       connHandle - connection message was received on
 * @param       pAttr - pointer to attribute
 * @param       pValue - pointer to data to be read
 * @param       pLen - length of data to be read
 * @param       offset - offset of the first octet to be read
 * @param       maxLen - maximum length of data to be read
 *
 * @return      Success or Failure
 */
static bStatus_t ble_uart_ReadAttrCB(uint16_t connHandle, gattAttribute_t *pAttr,
                                     uint8_t *pValue, uint16_t *pLen, uint16_t offset, uint16_t maxLen, uint8_t method)
{
    bStatus_t status = SUCCESS;
    PRINT("ReadAttrCB\n");

    // Make sure it's not a blob operation (no attributes in the profile are long)
    if(pAttr->type.len == ATT_BT_UUID_SIZE)
    {
        // 16-bit UUID
        uint16_t uuid = BUILD_UINT16(pAttr->type.uuid[0], pAttr->type.uuid[1]);
        if(uuid == GATT_CLIENT_CHAR_CFG_UUID)
        {
            *pLen = 2;
            tmos_memcpy(pValue, pAttr->pValue, 2);
        }
    }
    else
    {
        uint16_t uuid = BUILD_UINT16(pAttr->type.uuid[0], pAttr->type.uuid[1]);
        if(uuid == GATT_CLIENT_CHAR_CFG_UUID)
        {
            *pLen = 2;
            tmos_memcpy(pValue, pAttr->pValue, 2);
        }
    }
    //    else
    //    {
    //        if(!tmos_memcmp(pAttr->type.uuid, ble_uart_TxCharUUID, 16))
    //        {
    //            *pLen = 1;
    //            pValue[0] = '1';
    //        }
    //        else if(!tmos_memcmp(pAttr->type.uuid, ble_uart_RxCharUUID, 16))
    //        {
    //            PRINT("read tx char\n");
    //        }
    //    }

    return (status);
}

static int universal_memcmp(const void *p1, const void *p2, uint8_t len)
{
    const uint8_t *buf1 = (const uint8_t *)p1;
    const uint8_t *buf2 = (const uint8_t *)p2;
    
    // 逐字节对比，直到长度耗尽或发现不匹配
    for (uint8_t i = 0; i < len; i++)
    {
        if (buf1[i] != buf2[i])
        {
            // 返回差值（兼容标准memcmp返回规则）
            return (buf1[i] - buf2[i]);
        }
    }
    return 0; // 全部匹配
}
extern void Jump_OTA(void);
/*********************************************************************
 * @fn      simpleProfile_WriteAttrCB
 *
 * @brief   Validate attribute data prior to a write operation
 *
 * @param   connHandle - connection message was received on
 * @param   pAttr - pointer to attribute
 * @param   pValue - pointer to data to be written
 * @param   len - length of data
 * @param   offset - offset of the first octet to be written
 *
 * @return  Success or Failure
 */

/*********************************************************************
 * @fn      simpleProfile_WriteAttrCB
 *
 * @brief   Validate attribute data prior to a write operation
 *
 * @param   connHandle - connection message was received on
 * @param   pAttr - pointer to attribute
 * @param   pValue - pointer to data to be written
 * @param   len - length of data
 * @param   offset - offset of the first octet to be written
 *
 * @return  Success or Failure
 */

static bStatus_t ble_uart_WriteAttrCB(uint16_t connHandle, gattAttribute_t *pAttr,
                                        uint8_t *pValue, uint16_t len, uint16_t offset, uint8_t method)
{
    bStatus_t status = SUCCESS;
    //uint8_t notifyApp = 0xFF;
    // If attribute permissions require authorization to write, return error
    if(gattPermitAuthorWrite(pAttr->permissions))
    {
        // Insufficient authorization
        return (ATT_ERR_INSUFFICIENT_AUTHOR);
    }

    // if(pAttr->type.len == ATT_BT_UUID_SIZE)
    // {
        // 16-bit UUID
        uint16_t uuid = BUILD_UINT16(pAttr->type.uuid[0], pAttr->type.uuid[1]);
        if(uuid == GATT_CLIENT_CHAR_CFG_UUID)
        {
            status = GATTServApp_ProcessCCCWriteReq(connHandle, pAttr, pValue, len,
            offset, GATT_CLIENT_CFG_NOTIFY);
            if(status == SUCCESS && ble_uart_AppCBs)
            {
                uint16_t  charCfg = BUILD_UINT16(pValue[0], pValue[1]);
                ble_uart_evt_t evt;

                evt.type = (charCfg == GATT_CFG_NO_OPERATION) ? BLE_UART_EVT_TX_NOTI_DISABLED : BLE_UART_EVT_TX_NOTI_ENABLED;
                ble_uart_AppCBs(connHandle, &evt);
            }
        }
        if (offset != 0) 
        {
            return ATT_ERR_ATTR_NOT_LONG; // 不支持长属性分段写
        }
        // 5. 处理TX特征值写（设备名更新+普通数据）
        if (pAttr->handle == ble_uart_ProfileAttrTbl[RAWPASS_TX_VALUE_HANDLE].handle) 
        {
            uint8_t cmp_result = universal_memcmp(pValue, BLE_UART_NAME_CMD_PREFIX, BLE_UART_NAME_CMD_PREFIX_LEN);
            uint8_t cmp_result1 = universal_memcmp(pValue, BLE_UART_OTA_CMD_PREFIX, BLE_UART_OTA_CMD_PREFIX_LEN);
            // 检查是否是设备名更新命令
            if (len > BLE_UART_NAME_CMD_PREFIX_LEN && !cmp_result) 
            {
                uint8_t nameLen = len - BLE_UART_NAME_CMD_PREFIX_LEN;
                // 严格长度校验：避免内存越界
                // 核心修正：总长度 = 设备名段(2+nameLen) + 连接间隔段(5) + 发射功率段(2) ≤ 最大31字节
                uint16_t totalScanRspLen = (2 + nameLen) + 5 + 2;
                if (nameLen > 0 && nameLen < GAP_DEVICE_NAME_LEN && totalScanRspLen <= SCAN_RSP_DATA_MAX_LEN) 
                {
                    // 步骤1：更新业务层设备名数组
                    tmos_memset(attDeviceName, 0, GAP_DEVICE_NAME_LEN);
                    tmos_memcpy(attDeviceName, &pValue[BLE_UART_NAME_CMD_PREFIX_LEN], nameLen);

                    // 步骤2：更新GAP层设备名称（供读取0x2A00特征用）
                    GGS_SetParameter(GGS_DEVICE_NAME_ATT, GAP_DEVICE_NAME_LEN, attDeviceName);

                    // 步骤3：重构扫描响应数据（核心修复：保留原有字段，仅更新设备名段）
                    tmos_memset(scanRspData, 0, SCAN_RSP_DATA_MAX_LEN); // 清空原有数据
                    uint16_t scan_offset = 0; // 扫描响应数据写入偏移

                    // 3.1 重构设备名段
                    scanRspData[scan_offset++] = nameLen + 1; // 长度字段：类型(1) + 名称(len)
                    scanRspData[scan_offset++] = GAP_ADTYPE_LOCAL_NAME_COMPLETE; // 类型字段
                    tmos_memcpy(&scanRspData[scan_offset], attDeviceName, nameLen); // 名称内容
                    scan_offset += nameLen;

                    // 3.2 重构连接间隔段（复用原固定值）
                    scanRspData[scan_offset++] = 0x05; // 长度
                    scanRspData[scan_offset++] = GAP_ADTYPE_SLAVE_CONN_INTERVAL_RANGE; // 类型
                    scanRspData[scan_offset++] = LO_UINT16(DEFAULT_DESIRED_MIN_CONN_INTERVAL);
                    scanRspData[scan_offset++] = HI_UINT16(DEFAULT_DESIRED_MIN_CONN_INTERVAL);
                    scanRspData[scan_offset++] = LO_UINT16(DEFAULT_DESIRED_MAX_CONN_INTERVAL);
                    scanRspData[scan_offset++] = HI_UINT16(DEFAULT_DESIRED_MAX_CONN_INTERVAL);

                    // 3.3 重构发射功率段（复用原固定值）
                    scanRspData[scan_offset++] = 0x02; // 长度
                    scanRspData[scan_offset++] = GAP_ADTYPE_POWER_LEVEL; // 类型
                    scanRspData[scan_offset++] = 0; // 0dBm

                    // 步骤4：更新扫描响应数据实际长度
                    scanRspDataLen = scan_offset;

                    // 步骤5：重新设置扫描响应数据（使用实际长度）
                    GAPRole_SetParameter(GAPROLE_SCAN_RSP_DATA, scanRspDataLen, scanRspData);

                    #ifdef DEBUG
                    PRINT("Device name updated to: %s\n", attDeviceName);
                    #endif
                } 
                else if(len == BLE_UART_OTA_CMD_PREFIX_LEN && !cmp_result1)
                {
                    PRINT("jump OTA \n");
                    mDelaymS(5);
                    Jump_OTA();
                }
                else 
                {
                    status = ATT_ERR_INVALID_VALUE_SIZE; // 名称长度超限
                }
            }
        }

        // ?UUID
        if(pAttr->handle == ble_uart_ProfileAttrTbl[RAWPASS_RX_VALUE_HANDLE].handle)
        {
            if(ble_uart_AppCBs)
            {
                ble_uart_evt_t evt;
                evt.type = BLE_UART_EVT_BLE_DATA_RECIEVED;
                evt.data.length = (uint16_t)len;
                evt.data.p_data = pValue;
                ble_uart_AppCBs(connHandle, &evt);
            }

        }
    //}
    return (status);
}
/*********************************************************************
 * @fn          simpleProfile_HandleConnStatusCB
 *
 * @brief       Simple Profile link status change handler function.
 *
 * @param       connHandle - connection handle
 * @param       changeType - type of change
 *
 * @return      none
 */
static void ble_uart_HandleConnStatusCB(uint16_t connHandle, uint8_t changeType)
{
    // Make sure this is not loopback connection
    if(connHandle != LOOPBACK_CONNHANDLE)
    {
        // Reset Client Char Config if connection has dropped
        if((changeType == LINKDB_STATUS_UPDATE_REMOVED) ||
           ((changeType == LINKDB_STATUS_UPDATE_STATEFLAGS) &&
            (!linkDB_Up(connHandle))))
        {
            //ble_uart_TxCCCD[0].value = 0;
            GATTServApp_InitCharCfg(connHandle, ble_uart_TxCCCD);
            //PRINT("clear client configuration\n");
        }
    }
}

uint8_t ble_uart_notify_is_ready(uint16_t connHandle)
{
    return (GATT_CLIENT_CFG_NOTIFY == GATTServApp_ReadCharCfg(connHandle, ble_uart_TxCCCD));
}
/*********************************************************************
 * @fn          BloodPressure_IMeasNotify
 *
 * @brief       Send a notification containing a bloodPressure
 *              measurement.
 *先校验主机是否已开启透传特征值的 Notify 权限，
 *若权限已开启，则通过 BLE 协议栈发送 Notify 通知（携带串口数据）；若未开启，则直接返回失败，避免无效发送。
 * @param       connHandle - connection handle
 * @param       pNoti - pointer to notification structure
 *
 * @return      Success or Failure
 */
bStatus_t ble_uart_notify(uint16_t connHandle, attHandleValueNoti_t *pNoti, uint8_t taskId)
{
    //uint16_t value = ble_uart_TxCCCD[0].value;
    //// 1. 读取透传 TX 特征值的 CCCD 开关状态
    uint16_t value = GATTServApp_ReadCharCfg(connHandle, ble_uart_TxCCCD);
    // If notifications enabled
    // 2. 校验：主机是否已开启 Notify 权限
    if(value & GATT_CLIENT_CFG_NOTIFY)
    {
        // Set the handle
        // 3. 给 Notify 数据包设置「透传 TX 特征值的句柄」
        pNoti->handle = ble_uart_ProfileAttrTbl[RAWPASS_TX_VALUE_HANDLE].handle;

        // Send the Indication
        // 4. 调用协议栈底层接口，发送 Notify 通知
        //BLE 协议栈的核心 Notify 发送接口，
        //负责把 pNoti 中的数据（pValue 指向的串口数据）、长度（len）、句柄（handle）打包成 BLE 数据包，通过蓝牙无线发送给主机；
        return GATT_Notification(connHandle, pNoti, FALSE);
    }
    return bleIncorrectMode;
}

/*********************************************************************
*********************************************************************/
