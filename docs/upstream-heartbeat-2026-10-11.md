# 2026-10-11 上游心跳适配（沿用 1.12.5）

依据 rtms_sdk `cd63395b` 与 open_dial_for_artery `e4930fd`；本次不调整版本号。

- EG25 Roamlink 未初始化 SIM SDK 时，心跳可能为 `SIM:N/A`，信号由本轮完整
  LTE QENG 回复提供。`SINR:11dB` 保存为独立 SINR 11.0 dB，`RSSI:-75dBm`
  保存为 -75 dBm。SDK `SNR:180` 仍表示 18.0 dB，二者分开保存。
- artery 使用 `SINR_RAW` 和 `LTE_SRC:QENG`。原值编码取决于固件，不能按 dB
  换算、绘图或用于 SNR 阈值诊断。来源标记让有效 LTE RSRP/RSRQ 进入图表、
  小区统计和工程参考；SDK 原始 `RAT:N/A`、SRV/DENY 未知状态继续保留。
- 指标表与两个 CSV 导出追加 SINR(dB)、SINR_RAW、LTE_SRC；详情图增加 SINR
  切换项，HTML 报告单独绘制有明确 dB 单位的 SINR。SINR 不参与 SDK SNR 的
  均值或偏低诊断，也不自动套用 SNR 的工程分档。
- 明确的 N/A、非法单位和越界原值不补零；明确 N/A 不继承邻近旧 QENG 信号。
  SEAS 原始 QENG 的 SINR 不再被默认换算为 SDK SNR。

## 可重现的源码执行验证

```bash
make -C sim/hostrun_artery
bash sim/hostrun_artery/run_scenario.sh
make -C sim/hostrun_eg25
bash sim/hostrun_eg25/run_heartbeat.sh
make check-full
make perf
make windows-all
```

artery 新增六个心跳场景：MCM 未初始化、LTE 有效标志缺失、SDK 查询失败、
SDK 正常、AT ERROR、AT 超时。专用场景通过链接包装替换拨号线程的状态推进，
让真实产品 main 在受控 Roamlink 状态下打印心跳；默认四个场景仍执行真实
dial_task。SDK 桩采用真头的 `mcm_client_execute_command_sync_ex` 签名，
验证消息/响应大小与 1000 ms 参数，并填充对应结构体。

EG25 专用场景执行真实 AT 取值、LTE 解析和 `dial_log_heartbeat` 格式器，
覆盖有效信号、AT ERROR、AT 超时。它不执行完整 Roamlink 拨号/许可流程。

主机使用 PTY、SDK 桩和加速时钟；墙钟日志有量化误差，不能据此证明真机
每次心跳的准确间隔或硬件 SDK 的实际超时。尚无这两条提交对应的新真机日志。
手写边界样本、源码执行样本和既有真机基线分别验证，不混淆证据等级。

静态输出审计：modem_mng 35 个分支、1363 种形态；artery 5 个分支、330 种形态。
动态拼接的心跳字段另由上述执行场景和精确单位/缺失值回归覆盖。

## 验证记录

核心回归与独立 CSV 检查通过，9 个新增源码执行心跳场景通过精确值断言。
百万行性能测试通过，x64 MetricRow 仍为 232 字节。Windows x64/x86 交叉构建通过。
专用 Wine 界面检查通过：25 列、SINR 11.0 dB 复制、中英文 SINR 切换、实际 HTML
导出与 4 个 SINR 样本；截图和导出位于 `/tmp/idial-upstream-review.sbft1359/`。

`make check-full` 最终通过：60/60 个变异被抓住，0 存活、0 片段失配、
0 验证异常。新增 4 个变异专门检查 SINR 单位、SINR_RAW 与 SDK SNR 隔离、
QENG 来源识别和 RSSI dBm 后缀。两份静态夹具结构化输出分别为 752/752、
300/300 解析；无时间戳的控制台输出保留原文。

## 工作区复核后的列设置修复

指标列数统一取自 `kMetricColumnCount`；列宽应用、列菜单、单列命令、注册表
读取和工作会话编码/解码均支持 25 列。修复“常用/无线/全部”预设无法保存
会话，以及新增三列不能隐藏、不能单独开关、重启时掩码被截断的问题。
旧 22 列会话掩码按原选择读取；不自动改变已有列选择。时间列仍为必选，
超出现有列数的位仍被会话校验拒绝。版本保持 1.12.5。

新增回归覆盖六种预设的精确掩码与会话 ZIP 保存/恢复、旧掩码兼容及非法位；
Python 独立核对六份 ZIP 的 session.json 与文件哈希。专用界面回归增加六种
预设的 25 列可见性、三列单独开关，以及关闭后重新启动真实程序读取注册表。

本轮 `make check`、`make perf`、Windows x64/x86 构建和专用 Wine 界面检查通过。
`make check-full` 首轮为 58 个变异捕获、0 存活、0 片段失配、2 个编译失败或
超时异常；这两项随后以并发 1 单独复跑，2/2 捕获且 0 验证异常。因此合并
有效断言结果为 60/60 捕获，不把首轮异常计作通过。日志见
`/tmp/idial-columns-check-full.log`、`/tmp/idial-columns-mutation-retry.log` 和
`/tmp/idial-columns-ui.log`。界面烟测的加载等待已支持中英文，便于验证英文
设置下重新启动。根目录 x64 程序与本轮构建逐字节一致；未在真 Windows 运行。
