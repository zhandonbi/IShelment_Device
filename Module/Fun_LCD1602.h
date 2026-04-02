#ifndef __LCD_H
#define __LCD_H
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <string>

#include "Device.h"

using namespace std;

typedef unsigned char uint8_t;
typedef unsigned short int uint16_t;
typedef unsigned int uint32_t;

/**
 * @brief 转换为传感器接受的unsigned char类型
 *
 * @param target 目标字符串
 * @return unsigned char*
 */
unsigned char *toUC(const char *target) {
    unsigned char *pTmp = (unsigned char *)target;
    return pTmp;
}
unsigned char *toUC(std::string target) { return toUC(target.data()); }
unsigned char *toUC(int target) {
    char str[255];
    sprintf(str, "%d", target);
    return toUC(str);
}
unsigned char *toUC(double target) {
    char str[255];
    sprintf(str, "%f", target);
    return toUC(str);
}

class Fun_LCD1602 : public Device {
   private:
    void BSP_LCD1602_WriteBit(uint8_t *buf, uint8_t len);
    void BSP_LCD1602_ReadStatus();
    void BSP_LCD1602_WriteCommand(unsigned char WCLCD,
                                  unsigned char BuysC);  // BuysC为0时忽略忙检测
    void BSP_LCD1602_WriteData(unsigned char WDLCD);

   public:
    Fun_LCD1602(/* args */);
    void inputOne(unsigned char X, unsigned char Y, unsigned char DData);
    void DisplayListChar(unsigned char X, unsigned char Y, unsigned char *DData,
                         double speed);
    void DisplayListChar(unsigned char X, unsigned char Y, std::string DData,
                         double speed);
    void DisplayListChar(unsigned char X, unsigned char Y, const char *DData,
                         double speed);
    void DisplayListChar(unsigned char X, unsigned char Y, int DData,
                         double speed);
    void DisplayListChar(unsigned char X, unsigned char Y, double DData,
                         double speed);
    void reset(int line);
    void reset();
    ~Fun_LCD1602();
};

Fun_LCD1602::Fun_LCD1602(/* args */) {
    linkOpen("/dev/LCD1602", O_RDWR);
    if (fd < 0) {
        printf("Can't open device(LCD).");
    }
    BSP_LCD1602_WriteCommand(0x38, 1);  //显示模式设置,开始要求每次检测忙信号
    BSP_LCD1602_WriteCommand(0x08, 1);  //关闭显示
    BSP_LCD1602_WriteCommand(0x01, 1);  //显示清屏
    BSP_LCD1602_WriteCommand(0x06, 1);  // 显示光标移动设置
    BSP_LCD1602_WriteCommand(0x0C, 1);  // 显示开及光标设置
}
void Fun_LCD1602::BSP_LCD1602_WriteBit(uint8_t *buf, uint8_t len) {
    write(fd, (void *)buf, len);
}
void Fun_LCD1602::BSP_LCD1602_ReadStatus() {
    uint32_t count = 8000;
    unsigned char buf0[2] = {0x14, 0xFF};
    unsigned char buf1[2] = {0x15, 0xFF};
    BSP_LCD1602_WriteBit(buf0, 2);
    while (count--)
        ;
    BSP_LCD1602_WriteBit(buf1, 2);
}
void Fun_LCD1602::BSP_LCD1602_WriteCommand(unsigned char WCLCD,
                                           unsigned char BuysC) {
    uint32_t count = 800;
    unsigned char buf0[2] = {0x10, 0xFF};
    unsigned char buf1[2] = {0x11, 0xFF};
    if (BuysC) BSP_LCD1602_ReadStatus();  //根据需要检测忙
    buf0[1] = WCLCD;
    buf1[1] = WCLCD;
    BSP_LCD1602_WriteBit(buf1, 2);
    // while(count--);
    BSP_LCD1602_WriteBit(buf0, 2);
}  // BuysC为0时忽略忙检测
void Fun_LCD1602::BSP_LCD1602_WriteData(unsigned char WDLCD) {
    uint32_t count = 800;
    unsigned char buf0[2] = {0x18, 0xFF};
    unsigned char buf1[2] = {0x19, 0xFF};

    BSP_LCD1602_ReadStatus();  //检测忙
    buf0[1] = WDLCD;
    buf1[1] = WDLCD;

    BSP_LCD1602_WriteBit(buf1, 2);
    // while(count--);
    BSP_LCD1602_WriteBit(buf0, 2);
    // while(count--);
}
void Fun_LCD1602::inputOne(unsigned char X, unsigned char Y,
                           unsigned char DData) {
    Y &= 0x1;
    X &= 0xF;                        //限制X不能大于15，Y不能大于1
    if (Y) X |= 0x40;                //当要显示第二行时地址码+0x40;
    X |= 0x80;                       // 算出指令码
    BSP_LCD1602_WriteCommand(X, 0);  //这里不检测忙信号，发送地址码
    BSP_LCD1602_WriteData(DData);
}
void Fun_LCD1602::DisplayListChar(unsigned char X, unsigned char Y,
                                  unsigned char *DData, double speed) {
    unsigned char ListLength;
    ListLength = 0;
    Y &= 0x1;
    X &= 0xF;                          //限制X不能大于15，Y不能大于1
    while (DData[ListLength] >= 0x20)  //若到达字串尾则退出
    {
        if (X <= 0xF)  // X坐标应小于0xF
        {
            inputOne(X, Y, DData[ListLength]);  //显示单个字符
            ListLength++;
            X++;
            sleep(speed);
        }
    }
}
void Fun_LCD1602::DisplayListChar(unsigned char X, unsigned char Y,
                                  std::string DData, double speed) {
    unsigned char *target = toUC(DData.data());
    DisplayListChar(X, Y, target, speed);
}
void Fun_LCD1602::DisplayListChar(unsigned char X, unsigned char Y,
                                  const char *DData, double speed) {
    unsigned char *target = toUC(DData);
    DisplayListChar(X, Y, target, speed);
}
void Fun_LCD1602::DisplayListChar(unsigned char X, unsigned char Y, int DData,
                                  double speed) {
    unsigned char *target = toUC(DData);
    DisplayListChar(X, Y, target, speed);
}
void Fun_LCD1602::DisplayListChar(unsigned char X, unsigned char Y,
                                  double DData, double speed) {
    unsigned char *target = toUC(DData);
    DisplayListChar(X, Y, target, speed);
}

void Fun_LCD1602::reset() {
    BSP_LCD1602_WriteCommand(0x01, 1);
    BSP_LCD1602_WriteCommand(0x06, 1);  // 显示光标移动设置
    BSP_LCD1602_WriteCommand(0x0C, 1);
}
void Fun_LCD1602::reset(int line) {
    unsigned char clear[16] = {' '};
    if (line == 0) {
        DisplayListChar(0, 0, clear, 0.1);
    } else if (line == 1) {
        DisplayListChar(0, 0, clear, 0.1);
    } else {
        reset();
    }
}
Fun_LCD1602::~Fun_LCD1602() { linkClose(); }

#endif
