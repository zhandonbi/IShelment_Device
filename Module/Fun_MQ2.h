#ifndef ___MQ2__
#define ___MQ2__

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "Device.h"

class Fun_MQ2 : public Device {
   private:
    int driver_data[4];
    int ret;

   public:
    Fun_MQ2(/* args */);
    void update();
    bool getReady();
    bool getSmoke();
    ~Fun_MQ2();
};

Fun_MQ2::Fun_MQ2(/* args */) {
    linkOpen("/dev/MQ2", 0);
    if (fd < 0) {
        printf("Can't open device(MQ2)");
    }
}

void Fun_MQ2::update() {
    ret = read(fd, driver_data, sizeof(driver_data));  //读取模块驱动数据
    if (ret < 0) {
        printf("read err!\n");
    }
}

bool Fun_MQ2::getReady() {
    if (driver_data[3] > 0) {
        return false;
    } else {
        return true;
    }
}

bool Fun_MQ2::getSmoke() {
    if (driver_data[2] > 0) {
        return true;
    } else {
        return false;
    }
}

Fun_MQ2::~Fun_MQ2() { linkClose(); }

#endif