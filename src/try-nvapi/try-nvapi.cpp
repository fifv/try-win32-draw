/**
 * Control My Colorful iGame RTX 5070 RGB
 * Most code are copied and adopted from OpenRGB
 */

#include "nvapi.h"
#include <print>
#include <thread>

#define COLORFUL_PACKET_LENGTH_V1 11
#define I2C_SMBUS_READ            1
#define I2C_SMBUS_WRITE           0

const uint8_t I2C_ADDR = 0x61;



auto i2cXfer(NV_PHYSICAL_GPU_HANDLE handle, uint8_t addr, char read_write, int *size, uint8_t *data) {
    NV_STATUS ret;
    unsigned int unknown = 0;
    NV_I2C_INFO_V3 i2c_data;

    i2c_data.i2c_reg_address = NULL;
    i2c_data.reg_addr_size = 0;

    // Set up data buffer, zero bytes in length
    i2c_data.data = data;
    i2c_data.size = *size;

    // Always use GPU port 1 - this is where RGB controllers are attached
    i2c_data.is_ddc_port = 0;
    i2c_data.port_id = 1;
    i2c_data.is_port_id_set = 1;

    // Use default speed
    i2c_data.i2c_speed = 0xFFFF;
    i2c_data.i2c_speed_khz = NV_I2C_SPEED::NVAPI_I2C_SPEED_DEFAULT;

    // Load device address
    i2c_data.i2c_dev_address = (addr << 1);

    // Perform read or write
    if (read_write == I2C_SMBUS_WRITE) {
        ret = NvAPI_I2CWriteEx(handle, &i2c_data, &unknown);
    } else {
        ret = NvAPI_I2CReadEx(handle, &i2c_data, &unknown);

        *size = i2c_data.size;
        memcpy(data, i2c_data.data, i2c_data.size);
    }

    return (ret);
}

auto setRgbColor(NV_PHYSICAL_GPU_HANDLE handle, uint8_t r, uint8_t g, uint8_t b) -> void {
    uint8_t data_pkt[COLORFUL_PACKET_LENGTH_V1] = {0xAA, 0xEF, 0x12, 0x03, 0x01, 0xFF, r, g, b};

    int crc = 0;
    for (int i = 0; i < COLORFUL_PACKET_LENGTH_V1 - 2; ++i) {
        crc += data_pkt[i];
    }

    data_pkt[COLORFUL_PACKET_LENGTH_V1 - 2] = crc & 0xFF;
    data_pkt[COLORFUL_PACKET_LENGTH_V1 - 1] = crc >> 8;

    // bus->i2c_write_block(I2C_ADDR, COLORFUL_PACKET_LENGTH_V1, data_pkt);
    auto length = COLORFUL_PACKET_LENGTH_V1;
    auto xr = i2cXfer(handle, I2C_ADDR, I2C_SMBUS_WRITE, &length, data_pkt);
    std::println("i2cXfer: {} length: {}", xr, length);
}

auto main() -> int {
    auto r = NvAPI_Initialize();
    std::println("NvAPI Init: {}", r);


    static NV_PHYSICAL_GPU_HANDLE gpu_handles[64];
    static NV_S32 gpu_count = 0;
    NV_U32 device_id;
    NV_U32 ext_device_id;
    NV_STATUS res;
    NV_U32 revision_id;
    NV_U32 sub_system_id;

    NvAPI_EnumPhysicalGPUs(gpu_handles, &gpu_count);

    for (NV_S32 gpu_idx = 0; gpu_idx < gpu_count; gpu_idx++) {
        auto wtf = gpu_handles[gpu_idx];
        char device_name[2048];
        snprintf(device_name, 512, "Nvidia NvAPI I2C on GPU %d", gpu_idx);
        std::println("{}", device_name);

        res = NvAPI_GPU_GetPCIIdentifiers(gpu_handles[gpu_idx], &device_id, &sub_system_id, &revision_id, &ext_device_id);

        if (res == 0) {
            auto pci_device = device_id >> 16;
            auto pci_vendor = device_id & 0xffff;
            auto pci_subsystem_device = sub_system_id >> 16;
            auto pci_subsystem_vendor = sub_system_id & 0xffff;
            auto port_id = 1;


            std::println("pci_device: 0x{:X}", pci_device);
            std::println("pci_vendor: 0x{:X}", pci_vendor);
            std::println("pci_subsystem_device: 0x{:X}", pci_subsystem_device);
            std::println("pci_subsystem_vendor: 0x{:X}", pci_subsystem_vendor);
            std::println("port_id: 0x{:X}", port_id);


            for (int i = 0; i < 256; i++) {
                setRgbColor(gpu_handles[gpu_idx], 255, i, 255 - i);
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
            // setRgbColor(gpu_handles[gpu_idx], 255, 255, 0);
            // setRgbColor(gpu_handles[gpu_idx], 255, 0, 0);
            // setRgbColor(gpu_handles[gpu_idx], 0, 0, 0);
        }
    }
}
