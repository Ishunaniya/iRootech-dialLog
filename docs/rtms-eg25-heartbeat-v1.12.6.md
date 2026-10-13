# 1.12.6：跟进 modem_mng EG25 心跳与拨号状态

依据 `rtms_sdk` 提交 `ea5dbea10ce13d53932ff22a1581717ef9f0cbc8`（2026-10-12）。
产品版本号保持 1.12.5；本仓库按发布版本约定升为 1.12.6。

## 解析与诊断变化

- EG25 独立观察线程每 30 秒输出缓存心跳。出现 `SampleAge:Ns`（`N` 为秒数）时，
  指标时间按年龄回推到近似采样时间，并显示现有的推定时间标记，
  避免把旧信号和计数画成刚采集的数据。带 `STAGE` 且带 `ProgressAge` 或
  `SampleAge` 的观察心跳进入时间线；普通周期心跳仍留在指标视图。
- 启动阶段的 `CH:UNKNOWN` 不当成 SIM 或 Roamlink；EG25 带 `STAGE` 的未知通道心跳
  也可用于平台识别。FORCE_SIM 门控判断忽略 `UNKNOWN`，不会把“尚未选定通道”当作
  已选定非 SIM 通道。
- 时间线新增 `[STARTUP]`、`[SETUP TIMEOUT]`、`[NETWORK]` 标签，以保留进入策略状态机、
  准备超时和 PDP 地址缓存更新失败记录。既有 `[SDK]` 与 `[ROAMLINK]` 新日志沿用原事件处理。
- SIM 身份诊断继续兼容旧的 `status filled missing ICCID/IMSI via AT`，并识别新文案
  `filled missing ICCID/IMSI via AT`。
- 若心跳提供 `RX_VALID=0`/`rx_valid=0`，该条计数不会进入 RX 增量分析；缺少有效性字段时
  保持旧日志兼容。

## 证据边界

`SampleAge` 是单调时钟上的整秒年龄，回推的采样时间为近似值，故使用推定标记。上游提交
`ea5dbea` 修复了 RX 计数读取失败时的拨号决策，但目前心跳没有输出 RX 读取有效性字段；
对这类日志，离线分析无法区分“计数没有增长”和“读取失败后沿用旧值”。不要只凭平直的
`RX_PKT` 曲线断言空口或业务流量已停止。要作出这一区分，需要上游加入 RX 有效性日志字段。

上游的 nanomsg JSON 补零/`--raw` 兼容及 cellular 状态 JSON 的 IP/gateway 字段不属于本工具
当前的日志诊断输入，因此没有移植其请求处理或网络地址缓存代码。

## 工作区实现范围

更新了 EG25 心跳字段解析、指标时间回推、心跳诊断时间线筛选、平台与未知通道判断、事件标签
和 SIM 补齐文案识别。按 35 个本地/远端分支重扫 modem_mng 后，得到 29,419 个调用实例、
1,378 种静态输出形态；其中 EC200A/AG35 为 678 种，EG25 为 700 种。
`samples/sim/modem_mng_all_prints.log`、`.manifest.tsv` 和 `.calls.tsv` 已同步刷新。
该扫描是源码调用/格式清单，不代表本轮执行了全部结构化行解析、主机模拟或 GUI 回归；
既有测试结果不视为对 `ea5dbea` 的验证。
