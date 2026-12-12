#ifndef __REG_CH224A_H_
#define __REG_CH224A_H_



#define     CH224_ADDRESS               0x46    //高七位，最低位为读写位

//I2C状态寄存器
#define     CH224_I2C_FLAG              0x09
#define     _PG_FLAG            0x80
#define     _AVS_EXIST_FLAG     0x40
#define     _EPR_EXIST_FLAG     0x20
#define     _EPR_ACT_FLAG       0x10
#define     _PD_ACT_FLAG        0x08
#define     _QC3_ACT_FLAG       0x04
#define     _QC2_ACT_FLAG       0x02
#define     _BC_ACT_FLAG        0x01

//电压控制寄存器，修改请求电压
#define     CH224_VOLT_DATA             0x0A

//电流数据寄存器，获取当前电流
#define     CH224_CURR_DATA             0x50



/* AVS registers shared by CH224A/Q, CH224DS1 V2.1. */
//AVS电压配置寄存器，AVS控制
#define     CH224_AVS_VOLT_H            0x51
#define     CH224_AVS_VOLT_L            0x52



//PPS电压配置寄存器，PPS控制
#define     CH224_PPS_VOLT              0x53

//CH224_SRCCAPBUF~CH224_SRCCAPBUF+20(即0x72~0x8F)可获取当前充电头的SRCCAP
#define     CH224_SRCCAP_BUF            0x60


typedef  enum{
    VOLT_5V = 0,        /* 0 */
    VOLT_9V,            /* 1 */
    VOLT_12V,           /* 2 */
    VOLT_15V,           /* 3 */
    VOLT_20V,           /* 4 */
    VOLT_28V,           /* 5 */
    VOLT_PPS,           /* 6 */
    VOLT_AVS
}VOLT_ENUM;


//PPS申请说明：
//      首次申请PPS时先填写CH224_PPS_VOLT(单位100mV),然后将CH224_NDO_NUM设置为6
//      后续直接修改CH224_PPS_VOLT，即会自动申请对应电压
//      若需使用固定当或者退出I2C模式，请手动退出PPS，即将CH224_NDO_NUM修改为小于6的值
#endif