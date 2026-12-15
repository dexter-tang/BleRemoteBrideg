# 可选 Arduino-ESP32 核心库补丁

`arduino-esp32-3.3.11-bleclient.patch` 给 `BLEClient` 增加一个**按设备名字**
启用的连接兼容开关：

```cpp
extern bool bleClientSkipMtuExchange;  // 默认 false
```

固件只在广播名匹配 `电信语音遥控` / `Dlife-RC0002B` 时把它置为 `true`，
让 `BLEClient` 在 GAP 连接事件里跳过早期 MTU 交换。其他遥控器完全走
Arduino-ESP32 原版流程。

## 为什么需要

有实测表明，部分运营商 BLE HID 遥控器收到连接事件里的 MTU 请求后会立刻
断链；手机协议栈没有这个时序，因此手机能连而 ESP32 连不上。该补丁只影响
显式启用的 Peer，不改默认行为。

## 应用方法

在 Arduino-ESP32 3.3.11 的 `libraries/BLE` 目录执行：

```bash
git apply /path/to/ BleRemoteBrideg/patches/arduino-esp32-3.3.11-bleclient.patch
```

路径按你的本机环境替换。补丁只改：

- `libraries/BLE/src/BLEClient.h`
- `libraries/BLE/src/BLEClient.cpp`

## 不打补丁会怎样

固件源码里的 `compat_ble_client.cpp` 提供了同名弱符号，因此**不打补丁也能
正常编译、刷机和连接现有支持的遥控器**。只有需要这类运营商遥控器时才必须
打补丁。固件运行时日志会显示兼容开关是否启用。
