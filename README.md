# BMS 工程作品集

这个仓库记录我在嵌入式 BMS 样机联调和软件验证中的工作。主案例是一套 5 串锂电 BMS 功能样机，采用 STM32、TI BQ76920 和 FreeRTOS。我做过样机的数据采集与网页监控联调，并参与了充放电和保护功能验证。

| 内容 | 可以看到什么 |
| --- | --- |
| [5 串 BMS 样机联调与保护验证](docs/case-studies/5s-bms-bringup.md) | 样机的数据通路、放电过流触发与恢复的观察，以及实测证据的边界 |
| [C 语言过流计时示例](examples/overcurrent-timer/README.md) | 可在电脑上编译和运行的计时逻辑，覆盖边界、采样中断和计时回绕 |
| [如何验证过流计时](notes/overcurrent-timing.md) | 从“连续超限多久”的需求出发，推导测试场景 |

## 样机的数据通路

```mermaid
flowchart LR
    A["电芯电压、电流、温度"] --> B["BQ76920 采集"]
    B --> C["STM32 / FreeRTOS"]
    C --> D["保护判断与控制"]
    C --> E["UART 遥测"]
    E --> F["Web Serial 监控"]
```

样机已经打通采集与网页监控，并完成基础充放电联调。放电过流已有触发和恢复的观察。实际关断延时、测量精度、SOC 精度、均衡及温度保护仍需补齐相应的验证记录。

## 在电脑上运行测试

安装 CMake 与 C 编译器，然后在仓库根目录运行以下命令。示例使用合成输入，无需连接电池或开发板。

```sh
cmake -S examples/overcurrent-timer -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## 后续记录

- 用 [学习记录模板](notes/learning-log-template.md) 记录可复现的问题、排查过程和结果。
- 使用合成日志做 UART 日志解析，练习区分数据过期、保护标志和开关反馈。
- 从园林电动工具的官方公开资料里提取 BMS 功能要求，再把能验证的要求写成测试项。

仓库包含经整理的样机案例和独立的软件示例。示例是带测试的 AI 辅助参考实现，运行结果仅说明离线软件行为。公司工程文件、课程源码和现场原始数据未收录。
