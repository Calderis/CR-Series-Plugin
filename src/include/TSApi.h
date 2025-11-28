/**
 * @file TSApi.h
 * @author Zhong Jianfeng
 * @brief TS API
 * @version 0.1
 * @date 2022-01-12
 *
 * @copyright Copyright (c) 2022
 *
 */
#ifndef TS_API_H_
#define TS_API_H_
#include <stdint.h>

#ifdef TSAPI_EXPORTS
#define TSAPI __declspec(dllexport)
#else
#define TSAPI __declspec(dllimport)
#endif

#ifndef CALLBACK
#define CALLBACK __stdcall
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @addtogroup ts_api Api
 * @{
 */

///\~english the begin wavelength of spectral data
///\~chinese 光谱数据起始波长
#define tsWAVELENGTH_BEGIN 400
///\~english the end wavelength of spectral data
///\~chinese光谱数据终止波长
#define tsWAVELENGTH_END 700
///\~english the wavelength interval of spectral data
///\~chinese 光谱数据波长间隔
#define tsWAVELENGTH_STEP 10
///\~englisth spectral data count
///\~chinese 光谱数据个数
#define tsSPECTRAL_DATA_COUNT ((tsWAVELENGTH_END - tsWAVELENGTH_BEGIN) / tsWAVELENGTH_STEP + 1)
///\~english record name maximum length
///\~chinese 记录名称最大长度
#define tsRECORD_NAME_LENGTH 9

///\~english error code defines
///\~chinese 错误码定义
typedef enum tsErrorCode {
    tsNO_ERROR,           ///<\~english no error \~chinese 没有错误
    tsDEVICE_NOT_FOUND,   ///<\~english can not find the device \~chinese 找不到设备
    tsOPEN_DEVICE_FAILED, ///<\~english failed to open the device  \~chinese 打开设备失败
    tsDEVICE_NOT_OPEN,    ///<\~english the device has not open \~chinese 没有打开串口
    tsNO_SESSION,         ///<\~english no communication session \~chinese 没有建立连接
    tsDEVICE_BUSY,        ///<\~english the device is busy \~chinese 设备忙
    tsSEND_TIMEOUT,       ///<\~english sending timeout \~chinese 发送超时
    tsRECV_TIMEOUT,       ///<\~english receiving timeout \~chinese 接收超时
    tsREMOTE_ERROR,       ///<\~english failed to execute command \~chinese 执行失败，仪器返回错误码
    tsDEVICE_ERROR,       ///<\~english communication device error \~chinese 串口收错误
    tsINVALID_PACKET,     ///<\~english received invalid data packet \~chinese 无效数据包
    tsUNEXPECT_COMMAND,   ///<\~english received unexpected command \~chinese 非预期的命令应答
    tsUNCALIBRATED,       ///<\~english uncalibrated \~chinese 仪器未校准
    tsSTORAGE_IS_FULL,    ///<\~english the storage of the instrument has been full \~chinese 仪器存储空间已满
    tsCALIBRATION_FAILED, ///<\~english failed to calibrate  \~chinese 校准失败
    tsNOT_ENOUGH_STORAGE, ///<\~english there's no engouh storage in the instrument \~chinese 仪器存储空间不足
    tsINVALID_PARAMETER,  ///<\~english the instrument received invalid parameters \~chinese 无效参数
    tsINVALID_HANDLE,     ///<\~english the device is invalid \~chinese 无效句柄
    tsNOT_SUPPORTED,      ///<\~english not supported specified operation \~chinese 不支持的操作
} tsErrorCode;

///\~english specular component mode
///\~chinese 含光方式
typedef enum tsScMode {
    tsSCI = 0, ///< \~english specular component include \~chinese 包含镜面光
    tsSCE = 1, ///< \~english specular component exclude \~chinese 排除镜面光
    bstSCI_AND_SCE = 2, ///< SCI+SCE
    tsSC_MODE_NUM, ///< \~english the number of the specular component mode \~chinese 镜面光包含方式个数
} tsScMode;

///\~english measurement type
///\~chinese 测量类型
typedef enum tsOpticalMode {
    tsOPTICAL_MODE_REF = 0, ///< \~english reflectivity \~chinese 反射
    tsOPTICAL_MODE_TRA = 1, ///< \~english transmissivity \~chinese 透射
    tsOPTICAL_MODE_NUM,
} tsOpticalMode;

///\~english measurement aperture
///\~chinese 测量口径
typedef enum tsCaliber {
    tsPHI_4 = 0, ///< 4mm
    tsPHI_8 = 1, ///< 8mm
    tsCALIBER_NUM
} tsCaliber;

///\~english UV mode
///\~chinese UV模式
typedef enum tsUvMode {
    tsUV_CUT_NONE = 0,   ///< \~english uv cut none \~chinese UV 无截止
    tsUV_CUT_400, ///< \~english uv cut 400nm \~chinese UV 400nm 截止
    tsUV_CUT_420, ///< \~english uv cut 420nm \~chinese UV 420nm 截止
    tsUV_CUT_COUNT
} tsUvMode;

///\~english color data type
///\~chinese 记录中保存的颜色数据类型
typedef enum tsColorDataType {
    tsCOLOR_DATA_TYPE_SPECTRUM = 0, ///< \~english spectral data \~chinese 光谱数据
    tsCOLOR_DATA_TYPE_LAB,          ///< \~english CIE LAB data \~chinese 用户输入数据，只保存CIE LAB格式
} tsColorDataType;

///\~english color space
///\~chinese 颜色空间
typedef enum tsColorSpace {
    tsCIELAB,    ///< CIE LAB
    tsCIEXYZ,    ///< CIE XYZ
    tsCIEYxy,    ///< CIE Yxy
    tsCIELCH,    ///< CIE LCh
    tsCIELUV,    ///< CIE Luv
    tsHUNTERLAB, ///< Hunter LAB
    tsSRGB,      ///< sRGB
    tsMUNSELL,   ///< Munsell
    tsBETA_XY,   ///< βxy
    tsDIN_LAB99, ///< DIN Lab99
} tsColorSpace;

///\~english color difference formula
///\~chinese 色差公式
enum tsColorDiffFormula {
    tsCIEDE,     ///< ΔE*ab
    tsCIEDE94,   ///< ΔE*94
    tsCIEDE2000, ///< ΔE*2000 ΔE*00
    tsDECMC11,   ///< ΔE*cmc(1:1)
    tsDECMC21,   ///< ΔE*cmc(2:1)
    tsDECMC,     ///< ΔE*cmc(l:c)
    tsDIN_E99,   ///< DIN E99
    tsDEHUNTER,  ///< dE(Hunter)
};

///\~english color index
///\~chinese 颜色指标
enum tsColorIndex {
    tsCOLOR_INDEX_INVALID, ///< \~english none \~chinese 不选任何选项
    tsYELLOWNESS,          ///< \~english yellowness \~chinese 黄度指数
    tsWHITENESS,           ///< \~english whiteness\~chinese 白度指数
    tsSTRENGTH,            ///< \~english strength \~chinese 力份
    tsMETAMERISM_INDIEX,   ///< \~english metamerism index \~chinese 同色异谱指数
    tsOPACITY,             ///< \~english opacity \~chinese 遮盖度
    tsHUE_CLASSIFY_555,    ///< \~english 555 shade sorting code \~chinese 555色调分类
    tsSTAINING_FASTNESS,   ///< \~english staining fastness \~chinese 沾色牢度
    tsGARDNER_INDEX,       ///< \~english gardner index \~chinese 透射Garder指数
    tsCOLOR_FASTNESS,      ///< \~english color fastness \~chinese 变色牢度
    tsPT_CO_INDEX,         ///< \~english Pt-Co index \~chinese pt co指数
    tsGLOSS_8,             ///< \~english 8° gloss \~chinese 8度光泽度
};

///\~english standard illuminant
///\~chinese 标准光源定义
typedef enum tsStandardIlluminant {
    tsD65,
    tsD50,
    tsA,
    tsC,
    tsD55,
    tsD75,
    tsF1,
    tsF2,
    tsF3,
    tsF4,
    tsF5,
    tsF6,
    tsF7,
    tsF8,
    tsF9,
    tsF10,
    tsF11,
    tsF12,
} tsStandardIlluminant;

///\~english standard observer
///\~chinese 标准观察者角度
typedef enum tsStandardObserver {
    tsCIE1931, ///< \~english 2° observer, CIE1931 \~chinese 2度观察者角
    tsCIE1964, ///< \~english 10° observer, CIE1964 \~chinese 10度观察者角
} tsStandardObserver;

///\~english measurement parameter type
///\~chinese 测量参数类型
typedef enum tsMeasurementParameter {
    tsMP_TRANSMISSION_FLAG,    ///< \~english transmission flag \~chinese 透射标志
    tsMP_SC_MODE,              ///< \~english specular component, see @ref tsScMode \~chinese 镜面光测量方式 SCI/SCE设置，参考 @ref tsScMode
    tsMP_LENS_SWITCH_MODE,     ///< \~english lens switch mode \~chinese 透镜切换方式，对TS系列仪器无效
    tsMP_LENS_POSITION,        ///< \~english lens position \~chinese 透镜位置
    tsMP_MEASUREMENT_APERTURE, ///< \~english measurement aperture, see @ref tsCaliber \~chinese 口径，参考 @ref tsCaliber
    tsMP_UV_MODE,              ///< \~english uv mode, see @ref tsUvMode \~chinese UV模式，参考 @ref tsUvMode
    tsMP_STANDARD_ILLUMINANT,  ///< \~english standard illuminant, see @ref tsStandardIlluminant \~chinese 标准光源，参考 @ref tsStandardIlluminant
    tsMP_STANDARD_OBSERVER,    ///< \~english standard observer, see @ref tsStandardObserver \~chinese 标准观察者角度，参考 @ref tsStandardObserver
    tsMP_COLOR_SPACE,          ///< \~english color space, see @ref tsColorSpace \~chinese 颜色空间，参考 @ref tsColorSpace
    tsMP_COLOR_DIFF_FORMULA,   ///< \~english color difference formula, see @ref tsColorDiffFormula \~chinese 色差公式，参考 @ref tsColorDiffFormula
    tsMP_COLOR_INDEX,          ///< \~english color index, see @ref tsColorIndex \~chinese 使用的颜色指数，参考 @ref tsColorIndex
} tsMeasurementParameter;


#pragma pack(push)
#pragma pack(1)

///\~english device information
///\~chinese 设备信息，主要包括不变的内容
typedef struct tsDeviceInfo {
    char model[16];               ///< \~english instrument model \~chinese 仪器型号
    char optical[16];             ///< \~english optical structure \~chinese 光学结构
    char sn[16];                  ///< \~english serial number \~chinese 序列号
    char software_version[32];    ///< \~english software version \~chinese 软件版本号
    char hardware_version[16];    ///< \~english hardware version \~chinese 硬件版本号
    char white_board_number[16];  ///< \~english white board number \~chinese 白板编号
    char black_bucket_number[16]; ///< \~english black bucket number \~chinese 黑桶编号
    uint16_t standard_capacity;   ///< \~english standard record capacity \~chinese 标样容量
    uint16_t trial_capacity;      ///< \~english trial record capacity \~chinese 试样容量
    uint8_t reserved[4];
} tsDeviceInfo;

///\~english instrument status
///\~chinese 仪器状态，主要包括动态变化的内容
typedef struct tsInstrumentStatus {
    uint8_t caliber;            ///< \~english current measurement aperture \~chinese 口径
    uint8_t lens_pos;           ///< \~english current lens position \~chinese 透镜位置，未使用
    uint8_t transmission;       ///< \~english is transmission mode or not \~chinese 是否是透射
    uint8_t sc_mode;            ///< \~english current specular component mode \~chinese 镜面反射光测量方式
    uint8_t uv_mode;            ///< \~english current uv mode \~chinese UV模式
    uint8_t observer;           ///< \~english current standard observer setting \~chinese 观察者角度
    uint8_t light_type;         ///< \~english current standard illuminant setting \~chinese 当前光源设置
    uint8_t color_space;        ///< \~english current color space setting \~chinese 颜色空间
    uint8_t color_diff_formula; ///< \~english current color difference formula setting \~chinese 色差公式
    uint8_t color_index;        ///< \~english current color index setting \~chinese 颜色指数
    uint16_t standard_count;    ///< \~english current standard count \~chinese 已存标样数
    uint16_t trial_count;       ///< \~english current trial count (not valid) \~chinese 已存试样数
    uint8_t is_calibrated;      ///< \~english is calibrated or not \~chinese 是否已校正
    uint8_t lens_switch_mode;   ///< \~english lens switch mode \~chinese 透镜位置切换方式，未使用
    uint8_t reserved[4];        ///< \~english not used \~chinese 保留以
} tsInstrumentStatus;

///\~english white board setting
///\~chinese 白板参数
typedef struct tsWhiteBoardParameter {
    char sn[16];                      ///< \~english white board SN \~chinese 白板编号
    char inner_number[16];            ///< \~english internal number \~chinese 内部编号
    float sci[tsSPECTRAL_DATA_COUNT]; ///< \~english reflectances in SCI mode \~chinese 白板SCI下的反射率
    float sce[tsSPECTRAL_DATA_COUNT]; ///< \~english reflectances in SCE mode \~chinese 白板SCE下的反射率
} tsWhiteBoardParameter;

///\~english tolerance
///\~chinese 容差
typedef struct tsTolerance {
    float dE;           ///< \~english ΔE* limit \~chinese ΔE*的限制
    float dL_Lower;     ///< \~english lower limit of ΔL* \~chinese ΔL*的下限
    float da_Lower;     ///< \~english lower limit of Δa* \~chinese Δa*的下限
    float db_Lower;     ///< \~english lower limit of Δb* \~chinese Δb*的下限
    float dL_Upper;     ///< \~english upper limit of ΔL* \~chinese ΔL*的上限
    float da_Upper;     ///< \~english upper limit of Δa* \~chinese Δa*的上限
    float db_Upper;     ///< \~english upper limit of Δb* \~chinese Δb*的上限
} tsTolerance;

///\~english date/time
///\~chinese 日期时间结构体
typedef struct tsDateTime {
    uint16_t year;
    uint8_t month;
    uint8_t date;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint8_t reserved;
} tsDateTime;

///\~english color data
///\~chinese 样品颜色数据
typedef union tsColorData {
    ///\english spectral data multiplied by 10000, valid when record color data type is @ref tsCOLOR_DATA_TYPE_SPECTRUM
    ///\chinese 乘以10000后的光谱数据，当记录的颜色数据类型为 @ref tsCOLOR_DATA_TYPE_SPECTRUM 时有效
    uint16_t spectral_data[tsSPECTRAL_DATA_COUNT];

    ///\english CIE Lab data, valid when record color data type is @ref tsCOLOR_DATA_TYPE_LAB
    ///\chinese CIE Lab 数据，当记录颜色数据类型为 @ref tsCOLOR_DATA_TYPE_LAB 时有效
    struct {
        uint8_t observer;   ///< \~english standard observer \~chinese观察者角度
        uint8_t illuminant; ///< \~english standard illuminant \~chinese光源
        float values[3];    ///< \~english CIE Lab data \~chinese CIE Lab数据
    } user_data;
} tsColorData;

///\~english record flags
///\~chinese 记录的标志位
typedef union tsRecordFlags {
    uint32_t flag;
    struct _test_data_flag_struct {
        uint32_t optical_mode : 1; ///< see @ref tsOpticalMode
        uint32_t sc_mode : 2;      ///< see @ref tsScMode
        uint32_t uv_mode : 2;      ///< see @ref tsUvMode
        uint32_t caliber_size : 3; ///< see @ref tsCaliber
        uint32_t lens_pos : 3;     ///< not used
        uint32_t data_type : 2;    ///< the record color data type, see @ref tsColorDataType
        uint32_t lock : 1;         ///< lock flag
        uint32_t resvered : 2;
        uint32_t observer_angle : 8;    ///< standard observer when measured, see @ref tsStandardObserver
        uint32_t light_type : 8;        ///< standard illuminant when measured, see @ref tsStandardIlluminant
    } flag_struct;
} tsRecordFlags;

///\~english standard record
///\~chinese 标样结构
struct tsStandardRecord {
    tsRecordFlags flags;             ///< \~english record flags \~chinese 记录标志位
    uint32_t id;                     ///< \~english record id \~chinese 标样id, 32bit数据最大值是4294967296，不需要考虑反转的问题, id为0表示无效记录
    char name[tsRECORD_NAME_LENGTH]; ///< \~english record name \~chinese 名称
    tsDateTime date_time;            ///< \~english date/time \~chinese 采样日期
    tsColorData sci;                 ///< \~english color data in @ref tsSCI \~chinese SCI下测量的数据
    tsColorData sce;                 ///< \~english color data in @ref tsSCE \~chinese SCE下测量的数据
    tsTolerance tolerance;           ///< \~english tolerance setting \~chinese 如果容差标志位存在，使用该容差
    uint8_t reserve[77];             ///< \~english reserved data \~chinese 保留字节，对齐到256字节，flash一页的长度
    uint16_t check_sum;              ///< \~english check sum \~chinese 校验和
};

///\~english trial record
///\~chinese 试样结构
struct tsTrialRecord {
    tsRecordFlags flags;             ///< \~english record flags \~chinese 记录标志位
    uint32_t id;                     ///< \~english record id \~chinese 标样id, 32bit数据最大值是4294967296，不需要考虑反转的问题, id为0表示无效记录
    char name[tsRECORD_NAME_LENGTH]; ///< \~english record name \~chinese 名称
    tsDateTime date_time;            ///< \~english date/time \~chinese 采样日期
    uint32_t standard_id;            ///< \~english associated standard id \~chinese 所属标样的ID号
    tsColorData sci;                 ///< \~english color data in @ref tsSCI \~chinese SCI下测量的数据
    tsColorData sce;                 ///< \~english color data in @ref tsSCE \~chinese SCE下测量的数据
    uint8_t reserve[101];            ///< \~english reserved \~chinese 保留字节，对齐到256字节，flash一页的长度
    uint16_t check_sum;              ///< \~english check sum \~chinese 校验和
};

#pragma pack(pop)

///\~english the information of bluetooth slave device
///\~chinese 蓝牙从设备信息
typedef struct
{
    char name[16];        ///< \~english bluetooth name \~chinese 蓝牙名称
    char mac[16];         ///< \~english bluetooth address \~chinese 蓝牙地址
    int signal_intensity; ///< \~english bluetooth signal intensity \~chinese 信号强度
} tsBleSlave;

///\~english Device handle
///\~chinese 设备句柄
typedef void *tsHandle;


///\~english
///@brief callback function when received instrument measurement key event
///
///@param[in] is_standard is standard measurement or not
///@param[in] record if @b is_standard is true, pointer a @ref tsStandardRecord, else pointer a @ref tsTrialRecord
///@param[in] userData user data passed when call @ref tsSetMeasurementResultReceivedCallback
///
///\~chinese
///@brief 收到仪器按键测量上传的测试数据的回调函数
///
///@param[in] is_standard 是否是标样测量
///@param[in] record 如果 @b is_standard 是标样测量，为指向 @ref tsStandardRecord 的指针，否则为指向 @ref tsTrialRecord 的指针
///@param[in] userData 在设置该回调函数时传递的用户数，参看 @ref tsSetMeasurementResultReceivedCallback
typedef void(CALLBACK *tsMeasurementResultReceivedCallback)(bool is_standard, const void *record, void *userData);

/**
 * \~english enable debug log
 * \~chinese 开启调试日志
 */
TSAPI int tsEnableDebugLog();

/**
 * \~english disable debug log
 * \~chinese 关闭调试日志
 */
TSAPI void tsDiableDebugLog();

/**
 * \~english
 * connect to the instrument
 * @param[in] portName Specify the serial port name. If @c NULL will find the valid device automatically
 * @return the instrument handle if success, else will return @c NULL
 * \~chinese
 * 打开设备连接
 * @param[in] portName: 设备的串口号，如果为NULL则自动查找可用的设备
 * @return 成功返回设备句柄，否则返回NULL
 */
TSAPI tsHandle tsOpen(const char *portName);

/**
 * \~english
 * connect the the instrument by bluetooth dongle
 * @param[in] portName the serial port name of the bluetooth dongle
 * @param[in] slaveAddress the instrument's bluetooth address to connect; if @c NULL will search automatically
 * @return the instrument handle if success, else will return @c NULL
 *
 * \~chinese
 * 通讯蓝牙狗连接设备
 * @param[in] portName 蓝牙狗的串口名称，如果没有指定将自动查找
 * @param[in] slaveAddress 仪器蓝牙MAC地址，如果为NULL将连接信号最强的
 * @return 成功返回设备句柄，失败返回NULL
 */
TSAPI tsHandle tsOpenByBleDongle(const char *portName, const char *slaveAddress);

/**
 * \~english
 * scan the slave bluetooth devices
 * @param[in] portName the port name of the bluetooth dongle
 * @param[out] slaves bluetooth device information list, which end with an empty @ref tsBleSlave
 * @return error code
 * @note you must call \ref tsFree to slave informations.
 *
 * \~chinese
 * 扫描蓝牙从设备
 * @remark 使用该函数时要确保蓝牙狗的串口未被占用，该函数会打开蓝牙狗的串口，然后扫描所有从设备，完成后关闭串口
 * @param[in] portName 蓝牙狗的串口名，不能为空
 * @param[out] slaves 返回蓝牙从设备的列表，为空设备信息表示列表结束。
 * @return 错误码
 * @note 在使用完后要调用 @ref tsFree 释放 \b slaves 存储的内存。
 *
 * \~
 * @code
 *      tsBleSlave *slaves = NULL;
 *		if (slaves != NULL) {
 *			for (tsBleSlave *p = slave; p->name[0] != 0; p++) {
 *				printf("name: %s, MAC: %s, signal: %d\r\n", p->name, p->mac, p->signal_intensity);
 *			}
 *			tsFree(slaves);
 *		}
 * @endcode
 */
TSAPI tsErrorCode tsScanBleSlaves(const char *portName, tsBleSlave **slaves);

/**
 * \~english free the memory allocated by API
 * @param[in] ptr memory allocated by API
 *
 * \~chinese 释放由接口分配的内存
 * @param[in] ptr 由API分配的内存
 */
TSAPI void tsFree(void *ptr);

/**
 * \~english close the device connection
 * \~chinese 断开连接，关闭设备句柄
 */
TSAPI void tsClose(tsHandle handle);

/**
 * \~english detect a handle is valid or not
 * \~chinese 判断设备句柄是否有效
 */
TSAPI int tsIsValidHandle(tsHandle handle);

/**
 * \~english set the instrument measurement key event callback
 * @param[in] handle the connected device handle
 * @param[in] callback callback function when received a instrument measurement key event
 * @param[in] userData user data pass to the @b callback
 *
 * \~chinese 设置接收到仪器按键测量的测量结果时的回调
 * @param[in] handle 已打开的设备句柄
 * @param[in] callback 回调函数
 * @param[in] userData 调用回调时传递的用户数据
 */
TSAPI tsErrorCode tsSetMeasurementResultReceivedCallback(tsHandle handle, tsMeasurementResultReceivedCallback callback, void *userData);

/**
 * \~english get the port name connected via
 * @param[in] handle
 * @param[out] buf store the port name
 * @param[in] bufSize the size of @b buf
 *
 * \~chinese 获取连接的串口名
 * @param[in] handle
 * @param[out] buf 存储串口名
 * @param[in] bufSize @b buf 的大小
 */
TSAPI tsErrorCode tsGetPortName(tsHandle handle, char *buf, int bufSize);

/**
 * \~english get the device information
 * @param[in] handle
 * @param[out] info store the device information
 *
 * \~chinese 获取设备信息
 * @param[in] handle
 * @param[out] info 如果操作成功，存储设备信息
 */
TSAPI tsErrorCode tsGetDeviceInfo(tsHandle handle, tsDeviceInfo *info);
/**
 * \~english get the instrument status
 * @param[in] handle
 * @param[out] status store the instrument status
 *
 * \~chinese 获取仪器状态
 * @param[in] handle
 * @param[out] status 如果成功存储仪器状态
 * @return 错误码
 */
TSAPI tsErrorCode tsGetInstrumentStatus(tsHandle handle, tsInstrumentStatus *status);
/**
 * \~english measure standard
 * @param[in] handle
 * @param[out] record store the measure result
 * \~chinese 测量标样
 * @param[in] handle
 * @param[out] record 如果操作成功返回测量结果
 * @return 错误码
 */
TSAPI tsErrorCode tsMeasureStandard(tsHandle handle, tsStandardRecord *record);
/**
 * \~english measure trial record
 * @param[out] record store the measure result
 * \~chinese 测量试样
 * @param record 如果操作成功返回测量结果
 * @return 错误码
 */
TSAPI tsErrorCode tsMeasureTrial(tsHandle handle, tsTrialRecord *record);

/**
 * \~english do white calibration
 * \~chinese 白校准
 */
TSAPI tsErrorCode tsCalibrateWhite(tsHandle handle);

/**
 * \~english do black calibration (zero calibration)
 * \~chinese 黑校准
 */
TSAPI tsErrorCode tsCalibrateBlack(tsHandle handle);

/**
 * \~english get the standard total count in the instrument
 * @param[in] handle
 * @param[out] total store the standard total count
 *
 * \~chinese 获取标样总数
 * @param[in] handle
 * @param[out] total 存储标样总数
 * @return 错误码
 */
TSAPI tsErrorCode tsGetTotalStandards(tsHandle handle, uint32_t *total);

/**
 * \~english get the tiral record total count in the instrument
 * @param[in] handle
 * @param[out] total store the trial record total count
 *
 * \~chinese 获取试样总数
 * @param[in] handle
 * @param[out] total 存储试样总数
 * @return 错误码
 */
TSAPI tsErrorCode tsGetTotalSamples(tsHandle handle, uint32_t *total);

/**
 * \~english get the sample count associated with the specified standard ID.
 * @param[in] handle
 * @param[in] stdId standard ID
 * @param[out] count store the sample count
 * \~chinese 获取指定标样关联的试样个数
 * @param[in] handle
 * @param stdId 指定标样的ID，如果为-1则返回试样总数
 * @param count 存储与相应标样关联的试样个数
 * @return 错误码
 */
TSAPI tsErrorCode tsGetSampleCount(tsHandle handle, uint32_t stdId, uint32_t *count);

/**
 * \~english get standards from the instrument
 * @param[in] handle
 * @param[out] buffer to store the standards read from the instrument
 * @param[in] from start index to get
 * @param[in] count count to get
 * \~chinese 上传标样
 * @param[in] handle
 * @param[out] buffer 存储上传的标样缓冲区
 * @param[in] from 从第几个标样开始上传（从零开始）
 * @param[in] count 上传数量，必须大于零
 * @return 错误码
 */
TSAPI tsErrorCode tsUploadStandards(tsHandle handle, tsStandardRecord *buffer, uint32_t from, uint32_t count);

/**
 * \~english get trial record from the instrument
 * @param[in] handle
 * @param[out] buffer to store the trial records read from the instrument
 * @param[in] stdId specify the standard id which the trial record associated
 * @param[in] from start index to get
 * @param[in] count count to get
 * \~chinese 上传试样
 * @param[in] handle
 * @param[out] buffer 存储上传的试样的缓冲区
 * @param[in] stdId 要上传的试样关联的标样ID
 * @param[in] from 从标样的第几个试样开始上传（从零开始）
 * @param[in] count 上传的标样数量，如果为-1则上传从from开始的与指定标样ID关联的所有试样
 * @return 错误码
 */
TSAPI tsErrorCode tsUploadSamples(tsHandle handle, tsTrialRecord *buffer, uint32_t stdId, uint32_t from, uint32_t count);

/**
 * \~english write standards to the instrument
 * @param[in] handle
 * @param[in] standards standards to write
 * @param[in] count the number of standards to write
 *
 * \~chinese 向仪器中写入标样
 * @param[in] handle
 * @param[in] standards 要写入的标样
 * @param[in] count 写入的标样数
 * @return 错误码
 */
TSAPI tsErrorCode tsDownloadStandards(tsHandle handle, const tsStandardRecord *standards, uint32_t count);

/**
 * \~english delete specified standard
 * @param[in] handle
 * @param[in] standardId standard id to delete
 *
 * \~chinese 删除指定标样
 * @param[in] handle 已打开的设备句柄
 * @param[in] standardId 要删除的标样的ID，如果是0xFFFFFFFF就删除所有记录
 * @return 错误码
 */
TSAPI tsErrorCode tsDeleteStandard(tsHandle handle, unsigned standardId);

/**
 * \~english delete all records in the instrument
 * \~chinese 删除所有记录
 */
TSAPI tsErrorCode tsDeleteAllRecords(tsHandle handle);

/**
 * \~english delete trial record
 * @param[in] handle
 * @param[in] standardId standard ID associated with the trial record to delete
 * @param[in] sampleIndex the trial record index to delete;
 *            if the @p sampleIndex is 0xFFFFFFFF, will delete all trial record associated with the @p standardId
 * \~chinese 删除试样记录
 * @param[in] handle 已打开的设备句柄
 * @param[in] standardId 试样关联的标样记录；如果为0xFFFFFFFF就删除所有试样
 * @param[in] sampleIndex 要删除的试样的序号；如果为0xFFFFFFFF且standardId不是0xFFFFFFFF就删除标样关联的所有试样
 */
TSAPI tsErrorCode tsDeleteSample(tsHandle handle, unsigned standardId, unsigned sampleIndex);

/**
 * \~english set measurement parameter
 * @param[in] handle
 * @param[in] parameterType specify the parameter type
 * @param[in] value the parameter value, dependends the \p parameterType, it will be different,  @see tsMeasurementParameter
 *
 * \~chinese 设置测量参数
 * @param[in] handle 已打开的设备句柄
 * @param[in] parameterType 要设置的参数类型
 * @param[in] value 参数的值
 *
 * \~
 * @remark Demo:
 * @code
 * tsErrorCode err = tsSetMeasurementParameter(handle, tsMP_STANDARD_ILLUMINANT, (uint32_t)tsD65);
 * @endcode
 */
TSAPI tsErrorCode tsSetMeasurementParameter(tsHandle handle, tsMeasurementParameter parameterType, uint32_t value);

/**
 * \~english get measurement parameter
 * @param handle
 * @param parameterType specify the parameter type
 * @param pValue buffer to store the parameter value, dependends the \p parameterType, it will be different,  @see tsMeasurementParameter
 *
 * \~chinese 获取测量参数值
 * @param[in] handle 已打开的设备句柄
 * @param[in] parameterType 要获取的参数类型
 * @param[out] pValue 指向存储值的缓存
 *
 * \~
 * @remark Demo:
 * @code
 * uint32_t value;
 * tsErrorCode err = tsGetMeasurementParameter(handle, tsMP_STANDARD_ILLUMINANT, &value);
 * tsStandardIlluminant illuminant = (tsStandardIlluminant)value;
 * @endcode
 */
TSAPI tsErrorCode tsGetMeasurementParameter(tsHandle handle, tsMeasurementParameter parameterType, uint32_t *pValue);

/**
 * \~english get white board parameter
 * @param[in] handle
 * @param[out] param to store the white board parameter
 *
 * \~chinese 获取白板参数
 * @param[in] handle
 * @param[out] param 如果操作成功存储获取到的白板参数
 * @return 错误码
 */
TSAPI tsErrorCode tsGetWhiteBoardParameter(tsHandle handle, tsWhiteBoardParameter *param);

/**
 * \~english set white board parameter
 * @param[in] handle
 * @param[in] param the new white board parameter
 * \~chinese 设置白板参数
 * @param[in] handle
 * @param[in] param 新的白板参数
 * @return 错误码
 */
TSAPI tsErrorCode tsSetWhiteBoardParameter(tsHandle handle, const tsWhiteBoardParameter *param);

/**
 * \~english get specified color space data from the spectral data
 * @param[in] spectralData spectral data
 * @param[in] colorSpace specify the color space to convert
 * @param[out] values return the color values of @p colorSpace
 * \~chinese 从光谱数据转换为指定颜色空间的数据
 * @param[in] spectralData 光谱数据必须是从360nm到780nm，10nm间隔
 * @param[in] colorSpace 要转换到的颜色空间
 * @param[out] values 转换得到的相应颜色空间的值；values应该是一个长度为3的数组
 * @return 错误码
 *
 * \~
 * @remark Demo to get CIE Lab:
 * @code
 *  tsStandardRecord *record;
 *  float spectral_data[31];
 *  float vlues[3];
 *  for (int i = 0; i < 31; i++)
 *  {
 *		spectra_data[i] = record->sci[i] * 0.0001;
 *  }
 *  tsErrorCode err = tsGetColorDataFromColorData(spectra_data., tsCIELAB, values);
 *  if (err == tsNO_ERROR)
 *  {
 *		printf("L* = %.2f, a* = %.2f, b* = %.2f", values[0], values[1], values[2]);
 *  }
 * @endcode
 */
TSAPI tsErrorCode tsGetColorDataFromSpectralData(const float spectralData[tsSPECTRAL_DATA_COUNT],
                                                 tsColorSpace colorSpace, tsStandardIlluminant illuminant, tsStandardObserver observer, float values[3]);

/**
 * \~english convert CIE XYZ to specified color space
 * @param illuminant standard illuminant of @p xyz
 * @param observer standard observer of @p xyz
 * @param xyz CIE XYZ value
 * @param colorSpace specify color space to convert from CIE XYZ
 * @param values store color values of @p colorSpace
 *
 * \~chinese 将CIE XYZ转换为指定颜色空间的颜色数据
 * @param illuminant 标准光源
 * @param observer 标准观察者角度
 * @param xyz CIE XYZ 颜色空间下的值
 * @param colorSpace 从 CIE XYZ 转换到的颜色空间
 * @param values 存储 @p colorSpace 下的颜色值
 */
TSAPI tsErrorCode tsGetColorDataFromXyz(tsStandardIlluminant illuminant, tsStandardObserver observer,
                                        const float xyz[3], tsColorSpace colorSpace, float values[3]);

/**
 * \~english convert CIE LAB to specified color space
 * @param illuminant standard illuminant of @p lab
 * @param observer standard observer of @p lab
 * @param lab CIE LAB value
 * @param colorSpace specify color space to convert from CIE LAB
 * @param values store color values of @p colorSpace
 *
 * \~chinese 将CIE LAB转换为指定颜色空间的颜色数据
 * @param illuminant 标准光源
 * @param observer 标准观察者角度
 * @param lab CIE LAB 颜色空间下的值
 * @param colorSpace 从 CIE LAB 转换到的颜色空间
 * @param values 存储 @p colorSpace 下的颜色值
 */
TSAPI tsErrorCode tsGetColorDataFromLab(tsStandardIlluminant illuminant, tsStandardObserver observer,
                                        const float lab[3], tsColorSpace colorSpace, float values[3]);

/**@}*/ // end addtogroup API

#ifdef __cplusplus
} // end extern "C"
#endif

#endif // TS_API_H_
