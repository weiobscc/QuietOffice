# QuietOffice

[![License: Apache 2.0](https://img.shields.io/badge/License-Apache_2.0-blue.svg)](LICENSE)

QuietOffice 是一个纯净、轻量、离线优先、无广告的开源桌面办公套件。仓库地址：<https://github.com/weiobscc/QuietOffice>。

项目规划与架构决策见：

- [QuietOffice_Open_Source_Project_Plan_v1.1.md](QuietOffice_Open_Source_Project_Plan_v1.1.md)
- [QuietOffice_Open_Source_Project_Plan_v1.0.md](QuietOffice_Open_Source_Project_Plan_v1.0.md)（历史版本）

当前仓库处于 **P1：DOCX 原始块保留 POC** 阶段，只包含技术验证骨架，还不是可用的编辑器。

## POC 验证目标

1. 打开 DOCX 的 OOXML 包，按原始字节读取 `word/document.xml`。
2. 用独立的字节偏移扫描器定位 `w:body` 下的顶级 `w:p` / `w:tbl` 范围。
3. 只改写一个“简单可编辑段落”，其余顶级块逐字节复制回原 XML。
4. 保存后重新打开，验证未修改块的 SHA-256 不变、非 `document.xml` 部件内容不变。
5. 用 CLI 输出报告，便于拿真实 DOCX 做人工复核（Word / WPS 打开）。

## 环境要求

- Windows x64
- Visual Studio 2022（MSVC x64）
- CMake >= 3.24
- Qt 6.5 及以上；当前本机验证环境为 `D:/Qt/6.5.3/msvc2019_64`（v1.1 规划目标为 Qt 6.12 LTS）
- Git（首次配置时 FetchContent 会拉取 `minizip-ng 4.2.2`，其 `MZ_FETCH_LIBS=ON` 会继续拉取 zlib-ng）

## 构建

PowerShell：

```powershell
$env:QT_ROOT = "D:\Qt\6.5.3\msvc2019_64"
cmake --preset windows-msvc
cmake --build --preset windows-msvc-debug
ctest --preset windows-msvc-debug --output-on-failure
```

cmd：

```bat
set QT_ROOT=D:\Qt\6.5.3\msvc2019_64
cmake --preset windows-msvc
cmake --build --preset windows-msvc-debug
ctest --preset windows-msvc-debug --output-on-failure
```

首次配置需要下载并编译 `minizip-ng` 与 zlib-ng，耗时约 1–2 分钟。测试预设会把 `%QT_ROOT%\bin` 加入 `PATH`，无需手动部署 Qt DLL。

## 运行 POC CLI

先把 Qt 的 `bin` 目录加入 `PATH`（或把 `qo_poc_docx.exe` 拷贝到已部署 Qt DLL 的目录）：

```powershell
$env:PATH = "D:\Qt\6.5.3\msvc2019_64\bin;$env:PATH"

# 列出正文顶级块、能力分类与原因
.\build\windows-msvc\Debug\qo_poc_docx.exe inspect .\your.docx

# 替换指定“可编辑段落”，保存后自动校验未修改块与其余包部件
.\build\windows-msvc\Debug\qo_poc_docx.exe replace .\your.docx .\your_patched.docx 0 "New paragraph text"
```

`inspect` 的访问级别：

| 级别 | 含义 |
|---|---|
| `editable` | POC 可改写的简单段落：仅含 `w:pPr`、`w:r`，且 `w:r` 内仅含 `w:rPr`、`w:t` |
| `readonly` | 段落内含书签、批注、域、修订、内容控件等未支持结构；或表格（POC 只保留、不改写） |
| `placeholder` | 其他未支持的顶级正文元素（如 `w:sdt`、`w:sectPr`） |

`replace` 成功后退出码为 0；块保留或其余部件校验失败返回 2；参数或加载错误返回 1。

## 目录结构

```text
src/
  core/        qo_core：Error、FileStore（QSaveFile 原子保存 + .bak）
  ooxml/       qo_ooxml：Package（minizip-ng ZIP 部件）、XmlByteScanner（顶级块字节范围）
  writer/      qo_writer_core：DocxDocument、DocxBlockMap（POC 块保留与简单段落替换）
tools/
  poc_docx/    qo_poc_docx：inspect / replace CLI
tests/
  unit/        Qt Test：core、xml scanner、ooxml package、docx POC
```

依赖方向遵循 v1.1：`qo_writer_core -> qo_ooxml -> qo_core`；POC 阶段不创建 UI、Sheets、Slides 空 target。

## POC 当前限制

- 只验证“块保留 + 简单段落替换”链路；尚未接入 `QTextDocument` 编辑器、Qt Widgets 或主窗口。
- 段落改写会合并为一个 `w:r`，只保留首个 `w:pPr` 与首个 `w:rPr` 的原始内容；不保留多 run 格式与超链接等结构。
- 不支持增删块、表格/图片编辑、列表、查找、撤销、PDF 导出。
- `XmlByteScanner` 只识别 `w:` 前缀的 `w:body`、`w:p`、`w:tbl`；尚未支持任意命名空间前缀。
- ZIP 保存会重新压缩整个包；测试保证的是**解压后部件内容字节一致**，不是压缩后 ZIP 条目的原始压缩字节一致。
- 尚未实现 v1.1 要求的 ZIP/XML 安全阈值、Fuzz、恢复快照、QtNetwork 检查和完整安装包。
- 尚未在本机用 Microsoft Word / WPS 打开 POC 输出做人工复核；这是下一步真实文件验证的一部分。

## 下一步

1. 用 30 份左右真实 DOCX 跑 `inspect` / `replace`，覆盖书签、批注、域、修订、内容控件、表格和未知扩展。
2. 用 Microsoft Word、WPS 打开 `replace` 输出，确认文件可读且未修改内容保持原样。
3. 通过 POC 后，再按 v1.1 接入 `QTextDocument` 编辑模型、块级只读渲染、`FileStore` 恢复快照与安全限制。

## 许可证与归属

- QuietOffice 源代码采用 [Apache License 2.0](LICENSE) 授权。
- 版权与第三方依赖归属声明见 [NOTICE](NOTICE)；当前 POC 的依赖说明见 [third_party/README.md](third_party/README.md)。
- Qt 采用 LGPLv3 / 商业许可（当前动态链接）；minizip-ng 4.2.2 与 zlib-ng 采用 zlib License，均由构建系统在配置阶段拉取，不随本仓库分发。
- 正式发布前需补齐 `THIRD_PARTY_LICENSES.md`，并按规划 v1.1 的 ADR-0005 核对 Qt LGPLv3 分发义务。
