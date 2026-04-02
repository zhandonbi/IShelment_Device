#ifndef __JSD
#define __JSD
#include "Device.h"

/*ioctl 命令*/
#define I2C_TENBIT 0x0704 /* 0 for 7 bit addrs, != 0 for 10 bit */
#define I2C_SLAVE 0x0703  /* Use this slave address */
/* 三轴加速度lis331dlh设备地址*/
#define CHIP_ADDR 0x19
/*缓存大小*/
//#define PAGE_SIZE	7

class Fun_JSD : public Device {
   private:
    int n, res;
    unsigned char id;
    // arm为小端模式，高字节在前，低字节在后
    unsigned char datah[3] = {0};
    unsigned char datal[3] = {0};
    short data[3] = {0};

   public:
    Fun_JSD(/* args */);
    int read_LIS331(void* buff, unsigned char addr, size_t count);
    int write_LIS331(unsigned char addr, unsigned char data, size_t count);
    short* getData();
    unsigned char getID();
    ~Fun_JSD();
};

Fun_JSD::Fun_JSD(/* args */) {
    if (linkOpen("/dev/i2c-0", O_RDWR) <= 0) {
        printf( "Can't open device(JSD)");
    }
    if (-1 == ioctl(fd, I2C_TENBIT, 0)) {  //设置地址位长度为 7bit
        printf( "ioctl error on line from JSD");
    }
    if (-1 == ioctl(fd, I2C_SLAVE, CHIP_ADDR)) {  //设置从设备地址
        printf( "ioctl error on line from JSD");
    }
    getID();
    write_LIS331(0x20, 0x27, 1);  //配置CTRL_REG1寄存器
}

/**
 * @brief 读取三轴加速度传感器数据
 *
 * @param buff 缓存地址
 * @param addr 数据地址
 * @param count 读取字节数
 * @return int 成功读取为字节数，失败是-1
 */
int Fun_JSD::read_LIS331(void* buff, unsigned char addr, size_t count) {
    int res;
    if (-1 == write(fd, &addr, 1)) {  //发送读取地址
        printf("write_LIS331 err on line %d\n", __LINE__);
        return -1;
    }
    res = read(fd, buff, count);  //读取count个字节数据数据到buff缓存区
    return res;
}

/**
 * @brief 获取数据
 *
 * @return short* 返回数据组0-X,1-Y,2-Z
 */
short* Fun_JSD::getData() {
    datal[0] = 0;
    datal[1] = 0;
    datal[2] = 0;
    datah[0] = 0;
    datah[1] = 0;
    datah[2] = 0;
    data[0] = 0;
    data[1] = 0;
    data[2] = 0;
    read_LIS331(&datah[0], 0x29, 1);     //读取OUT_X_H寄存器数值
    read_LIS331(&datal[0], 0x28, 1);     //读取OUT_X_L寄存器数值
    read_LIS331(&datah[1], 0x2b, 1);     //读取OUT_Y_H寄存器数值
    read_LIS331(&datal[1], 0x2a, 1);     //读取OUT_Y_L寄存器数值
    read_LIS331(&datah[2], 0x2d, 1);     //读取OUT_Z_H寄存器数值
    read_LIS331(&datal[2], 0x2c, 1);     //读取OUT_Z_L寄存器数值
    data[0] = datah[0] << 8 | datal[0];  //合并数值
    data[1] = datah[1] << 8 | datal[1];
    data[2] = datah[2] << 8 | datal[2];
    return data;
}

/**
 * @brief 获取设备信息
 *
 * @return unsigned char
 */
unsigned char Fun_JSD::getID() {
    read_LIS331(&id, 0x0f, 1);  //读取传感器WHO_AM_I寄存器信息
    return id;
}

/**
 * @brief 向三轴加速度传感器写入数据
 *
 * @param addr 写入地址
 * @param data 写入数据
 * @param count 写入字节数
 * @return int 成功：写入的字节数；失败：-1
 */
int Fun_JSD::write_LIS331(unsigned char addr, unsigned char data,
                          size_t count) {
    int res;
    int i;
    unsigned char sendbuffer[count + 1];

    sendbuffer[0] = addr;
    sendbuffer[1] = data;

    res = write(fd, sendbuffer, count + 1);
    return res;
}

Fun_JSD::~Fun_JSD() { linkClose(); }

#endif