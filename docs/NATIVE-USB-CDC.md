# 原生 USB 口开发板适配（USB CDC on boot）

本项目默认按 ESP32-C3 外接 USB-UART 芯片的开发板构建，此时 Arduino 的
`Serial` 指向 UART0，网页配网用的 Improv 串口协议和调试命令都走这条 UART。

部分 ESP32-C3 板子**只有原生 USB 口**，USB 直接接在芯片的 USB Serial/JTAG
引脚上，板上没有 CH343 / CP210x 之类的串口芯片。这类板子必须用原生 USB
CDC 构建，否则浏览器配网页握不到串口，`Next` 后会回到没有配网入口的页面。

## 构建

仓库脚本已支持两种构建：

```powershell
# 外接 USB-UART 芯片的板子（默认）
.\scripts\build.ps1

# 只有原生 USB 口的板子
.\scripts\build.ps1 -CdcOnBoot
```

`-CdcOnBoot` 通过 FQBN 菜单项 `CDCOnBoot=cdc` 打开 USB CDC。不要改用
`--build-property build.extra_flags=-DARDUINO_USB_MODE=1 ...`：ESP32 核心把
`build.extra_flags.esp32c3` 单独定义，命令行里的通用 `build.extra_flags`
会被它覆盖，表面上编译成功，实际 `Serial` 仍然指向 UART0。

## 烧录后的行为

- 原生 USB 板烧录后必须**物理断电重插**；软件复位不会让 CDC 枚举重新完成。
- 重插后 PC 会枚举出一个 USB CDC 串口，Improv 配网和 `status` / `wifi on`
  等命令都在该串口上工作。
- 外接串口芯片的板子保持原样，不要使用 `-CdcOnBoot`。

## 验证要点

1. `status` 能看到固件启动横幅。
2. `wifi status` 能返回配置页地址。
3. 浏览器配网页能完成 Improv 握手，`Next` 后进入 Wi-Fi 表单。

相关背景见 [`PITFALLS.md`](PITFALLS.md) 与 [`SERIAL-CONSOLE.md`](SERIAL-CONSOLE.md)。
