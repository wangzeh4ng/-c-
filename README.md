# 简历急救站（C 语言版）

一个在 Windows 终端运行的**简历生成器**：填写个人信息、选择模板、保存/加载、导出 HTML 简历。由网页版改写为纯 C 语言控制台程序，作为「AI 辅助完成的 C 语言项目」提交。

## 项目简介

- **语言**：C（Windows 平台，使用 Windows Console API 设置 UTF-8 编码与清屏）
- **依赖**：仅标准 C 库 + Windows API，无第三方库
- **源码**：`resume_station.c`（单文件，约 420 行）
- **用途**：菜单式编辑简历、实时预览、二进制存档、4 套模板、导出可打印为 PDF 的 HTML 简历

## 功能特性

1. **编辑简历** —— 逐项填写姓名、求职意向、联系方式、教育/实习/项目经历、技能、证书、自评；多行内容以单独一行 `END` 结束
2. **查看简历** —— 终端内排版预览
3. **保存 / 加载** —— 存到 `resume_data.dat`（二进制结构体存档）
4. **选择模板 / 解锁** —— 4 套模板，高级模板需输入解锁码（默认 `RESUME2026`，源码顶部 `UNLOCK_CODE` 宏可改）
5. **导出 HTML** —— 生成 `resume.html`，浏览器打开后「打印 → 另存为 PDF」

程序预填了一份 C++ 方向的示例简历，启动即可看到效果。

## 编译命令

### 方式一：MinGW-w64（gcc）

```bash
gcc -std=c99 -Wall -Wextra -O2 -o resume_station.exe resume_station.c
```

### 方式二：MSVC（Visual Studio 开发者命令提示符）

```cmd
cl /W4 /O2 /utf-8 /Fe:resume_station.exe resume_station.c
```

> 该程序使用 Windows Console API，需在 Windows 下编译。若在 MSVC 环境下编译，源码已定义 `_CRT_SECURE_NO_WARNINGS` 以避免安全函数警告。

## 运行命令

```cmd
resume_station.exe
```

直接双击编译生成的 exe 也可运行。

## 操作说明

启动后按提示回车进入主菜单，输入数字选择功能：

| 选项 | 功能 |
|---|---|
| 1 | 编辑简历 |
| 2 | 查看简历 |
| 3 | 保存简历（resume_data.dat） |
| 4 | 加载简历 |
| 5 | 选择模板 / 解锁 |
| 6 | 导出 HTML 简历（resume.html） |
| 0 | 退出 |

编辑多行字段（工作/项目描述、证书、自评）时，每行输入一条，单独输入一行 `END` 表示结束。

## 项目结构

```
.
├── resume_station.c   # C 语言源码（单文件完整程序）
└── README.md          # 本说明文件（含编译运行命令）
```

## 难度与参数调整

源码顶部集中定义了可调整的配置：

- `UNLOCK_CODE`：高级模板解锁码
- `DATA_FILE` / `OUT_FILE`：存档与导出文件名
- `TPL_BASIC` 等模板编号
- `Resume` 结构体各字段长度（如 `job_desc[1200]`）可按需增减
