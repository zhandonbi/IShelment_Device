#ifndef ___BaseDevice
#define ___BaseDevice
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include <string>

class Device {
   protected:
    const char *path;
    int fd;

   public:
    Device();
    void setPath(const char *target);
    int linkOpen(int open_method);
    int linkOpen(const char *device_path, int open_method);
    void linkClose();
    ~Device();
};

Device::Device() {}
/**
 * @brief 连接指定设备
 *
 * @param openMethod 设备读取方式
 * @return int 如果读取不成功则返回-1
 */
int Device::linkOpen(int open_method) {
    fd = open(path, open_method);
    return fd;
}
/**
 * @brief 与指定设备链接
 *
 * @param open_method 设备打开方式
 * @param device_path 设备地址/路径
 * @return int
 */
int Device::linkOpen(const char *device_path, int open_method) {
    setPath(device_path);
    linkOpen(open_method);
    return fd;
}
/**
 * @brief 关闭与设备的连接
 *
 */
void Device::linkClose() { close(fd); }
/**
 * @brief 设置设备路径
 *
 * @param target 设备路径
 */
void Device::setPath(const char *target) { path = target; }

Device::~Device() {}

#endif