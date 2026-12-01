# 黑脉 · 感染区：C 语言控制台演示与资料归档

本仓库包含两部分：一个 **AI 辅助完成、可运行的 C 语言项目**，以及《黑脉 · 感染区》游戏的原始资料归档。

## 一、C 语言项目（作业提交主体）

- 源码：`src/blackvein_miner.c`
- 语言：标准 C（C99），无第三方库
- 内容：确定性矿洞生成、逐层挖掘、能量消耗、晶体充能、钻头/电池两类模组升级、胜负判定与计分。灵感来自《黑脉 · 感染区》的资源循环，但它是独立编写、可单独运行的命令行程序。

### 编译命令

**GCC / Clang（Linux、macOS、WSL、MinGW）：**

```bash
gcc -std=c99 -O2 -Wall -o blackvein_miner src/blackvein_miner.c
```

**MSVC（Windows，x64 Native Tools Command Prompt）：**

```bat
cl /nologo /W3 /Fe:blackvein_miner.exe src\blackvein_miner.c
```

### 运行命令

```bash
# GCC / Clang
./blackvein_miner

# MinGW / MSVC（Windows）
blackvein_miner.exe
```

启动后输入命令：

```text
help                 查看全部命令
status               查看深度、能量、模组等级
look                 查看下方五层矿洞
dig                  挖掘当前格子并下潜一层
move 3               移动到第 3 列（消耗 2 能量）
bag                  查看背包
recharge             消耗 1 个能量晶体恢复 60 能量
upgrade drill        消耗 3 铁 + 2 金，降低挖掘耗能
upgrade battery      消耗 2 晶体 + 3 金，提高能量上限
quit                 退出
```

示例会话：

```text
> dig
> dig
> move 3
> dig
> dig
> recharge
> bag
> status
> quit
```

程序在 MSVC 14.51 / Windows x64 下编译并运行通过，已验证包含挖掘、移动、充能、升级和“切断源体核心”完整通关流程。

## 二、游戏资料归档

《黑脉 · 感染区》（BLACK VEIN: QUARANTINE）原游戏是 **JavaScript + Three.js r160 + Canvas2D + WebAudio** 的单文件网页，**不是 C / C++ 项目**。归档文件如下：

| 文件 | 说明 |
|---|---|
| `黑脉感染区_三份资料分析报告.md` | 游戏总结、技术栈认定、玩法/叙事分析与交叉验证结论 |
| `故事设定.md` | 世界观、角色、感染体、数据日志、结局与操作说明 |
| `问题排查与避坑记录.md` | v5 → v10 的工程复盘、验证方法与发布清单 |
| `deep-drill-standalone.html` | 游戏本体，单文件 HTML，约 634 KB |

直接用浏览器打开 `deep-drill-standalone.html` 即可游玩；无 WebGL 时会自动切换到 2D 兼容模式（也可按 `M` 手动切换）。原游戏操作：WASD 移动，鼠标/拖拽转动灯锥，按住左键挖掘或钻击，空格跳跃，`E` 交谈，`B`/`I` 物资仓，`1`/`2`/`3` 装配模组，`Esc` 暂停。

## 三、脱敏与授权说明

- 仓库中**没有**任何访问令牌、密码、临时上传凭证、个人本地路径或批改账号信息。
- 报告中保留的三条空间节点 ID 仅作为资料出处，不含登录凭据。
- 原始资料未出现游戏作者、许可证或版权声明，HTML 仍带平台编辑元数据；本仓库只作资料归档，不代表已取得游戏授权或已确定许可证。

归档与 C 项目提交时间：2026-12-01。
