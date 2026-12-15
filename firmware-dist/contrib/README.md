# 贡献分支固件

这是本贡献分支的编译产物，不是上游正式发布版。二进制里不包含任何 Wi-Fi 凭据、IP 地址或遥控器地址。

- `MiRemoteBridge-v0.1.1-contrib-native-usb-app.bin` — SHA-256 `ee83287db9c116ae7d0a0a13a0e404dcbdbd8fb0bbf5386436a9032f28d0fa76`
- `MiRemoteBridge-v0.1.1-contrib-native-usb-merged.bin` — SHA-256 `ec32b0873f24cc9ce9151288fd0d05a7a77cff784243e3529177b6ca1433d9f9`
- `MiRemoteBridge-v0.1.1-contrib-uart-app.bin` — SHA-256 `389b0d185e9f2d68ce47d395f91c56100ddc053c02fa8582a38d052d56ad2a26`
- `MiRemoteBridge-v0.1.1-contrib-uart-merged.bin` — SHA-256 `96c732f07fed55ca21b7feefbbc99b8b182f11fe6c0e86907cbd4c0f6ddbabb9`

## 与原版 v0.1.1 固件的区别

- 修正原生 USB 口开发板的 CDC 编译选项：使用 FQBN `CDCOnBoot=cdc`，不再被核心库的 `build.extra_flags.esp32c3` 覆盖。
- 配对失败后的临时 bond 清理不再把中央任务卡死；槽位事务增加 10 秒超时，网页 API 请求增加 8 秒超时。
- 附近设备缓存由 30 秒延长到 120 秒，选择遥控器弹窗每 2 秒刷新。
- 按广播名（而不是 MAC）对 `Dlife-RC0002B` / `电信语音遥控` 启用定向 MTU 兼容路径，并对 HID Report 的 CCCD 订阅增加短重试。
- 其余遥控器保持原版 MTU 交换与订阅流程；新增核心库补丁为可选项。
