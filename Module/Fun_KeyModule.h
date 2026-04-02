#ifndef __KMODULE
#define __KMODULE

#include <fcntl.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "../Phone/Phone.h"

#include "Device.h"

class Fun_KeyModule : public Device {
   private:
    int before;

   public:
    Fun_KeyModule();
    int getInput();
    int getLastInput();
    int getVailInput();
    ~Fun_KeyModule();
};

Fun_KeyModule::Fun_KeyModule(/* args */) {
    linkOpen("/dev/KeyModule", O_RDWR);
    if (fd < 0) {
        printf("Can't link to Device(KeyModule)");
    }
}
/**
 * @brief 获取任意时刻输出
 *
 * @return int
 */
int Fun_KeyModule::getInput() {
    int buf = 0;
    read(fd, &buf, 4);
    if (buf > 0) {
        before = buf;
        return buf;
    }
    return -1;
}
/**
 * @brief 获取上一次有效输出
 *
 * @return int
 */
int Fun_KeyModule::getLastInput() { return before; }
/**
 * @brief 获取有效输出，注意此方法将阻塞到有有效输出为止
 * 
 * @return int 
 */
int Fun_KeyModule::getVailInput() {
    int buf = 0;
    while (!orBUSY) {
        buf=getInput();
        if(buf>0){
            return buf;
        }
        usleep(10000);
    }
}
Fun_KeyModule::~Fun_KeyModule() { linkClose(); }

#endif