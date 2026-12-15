# 贡献分支改动说明

本分支基于上游 `master` 的 `v0.1.1`，只做兼容性修复与实测支持的遥控器扩展，
不改变原项目的架构、配网机制、按键映射规则和配置页交互模型。

## 1. 原生 USB 口开发板（USB CDC）

原项目默认按“ESP32-C3 + 外接 USB-UART 芯片”构建，`Serial` 指向 UART0。
只有原生 USB 口的板子需要 `-CdcOnBoot`。原脚本尝试用
`--build-property build.extra_flags=...` 设置 CDC 宏，但 Arduino-ESP32 3.3.11
的核心为 C3 单独定义了 `build.extra_flags.esp32c3`，命令行里的通用
`build.extra_flags` 会被覆盖，导致“编译成功但串口仍是 UART0”。

修改：

- `scripts/_common.ps1`：改用 FQBN 菜单 `CDCOnBoot=cdc`。
- `docs/NATIVE-USB-CDC.md`：说明两种板子的构建、烧录和验证步骤。

外接串口芯片的板子保持默认构建，行为不变。

## 2. 配网与槽位事务稳定性

修复三类会让网页“点完没反应”的问题：

- `discardUnassigned()` 在没有活动连接或没有 bond 时原本返回 `false`，
  导致中央任务永久停留在临时 Peer 清理分支，后续槽位事务再也无法完成。
  现在清理按“尽力而为”处理并始终返回 `true`。
- `serviceSlot()` 增加 10 秒事务超时。中央任务无法到达暂停点时，保留已有
  配置、清除 `busy` 并报错，不再让页面一直轮询。
- 网页 `req()` 增加 8 秒 `AbortController` 超时；附近设备列表 TTL 从 30 秒
  延长到 120 秒，选择弹窗打开期间每 2 秒刷新，间歇广播的遥控器更容易出现。

## 3. 中国电信 Dlife-RC0002B 语音遥控

按广播名识别 `电信语音遥控` / `Dlife-RC0002B`，不按 MAC 地址硬编码。
该遥控器是标准 HOGP HID 设备，但在 Arduino-ESP32 3.3.11 上有两个兼容性问题：

1. `BLEClient` 在 GAP 连接事件里立即发起 MTU 交换，该遥控器会立刻断链；
2. 部分 HID Report 特征的 CCCD 发现会先返回 ATT 错误，导致键码 Report 没订阅上。

修复范围严格按名字限定：

- `patches/arduino-esp32-3.3.11-bleclient.patch` 给 `BLEClient` 加一个默认
  `false` 的开关；固件只对上述名字置 `true`，跳过早期 MTU 交换。不打补丁时
  固件仍可编译，其他遥控器行为完全不变。
- `rc003_client.cpp` 对同类遥控器增加最多 4 次、总延时不到半秒的 CCCD
  订阅重试；其他遥控器维持原重试策略。
- 学习槽位的按键学习、重命名和快捷键逻辑未改动，按键仍按原流程逐个学习。

实测结果：遥控器可完成配对、5+ 条 HID Report 订阅成功、状态进入 `READY`，
音量、方向、OK、菜单、返回、语音等按键能进入槽位映射列表。

## 4. 贡献固件

`firmware-dist/contrib/` 提供两个编译变体的 APP 与整片镜像：

- `native-usb`：原生 USB 口板子，使用 `CDCOnBoot=cdc`
- `uart`：外接 USB-UART 芯片的板子，使用默认 UART0

版本号为 `v0.1.1-contrib`，与上游正式发布版区分。固件镜像不包含调试账号、
Wi-Fi 名称/密码、IP 地址或遥控器 MAC 地址。SHA-256 校验值见该目录 README。

## 5. 未改动的部分

- 不改 HID 输出描述符、键码表、预设快捷键和 Windows 配对流程；
- 不改认证机制、WebSocket 协议、配置页视觉与语言资源；
- 不改发布目录 `firmware-dist/latest/`，避免覆盖官方发布产物；
- 不把任何调试日志、个人地址或凭据提交到仓库。
