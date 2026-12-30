# QuietOffice 开源项目规划书

**版本：** v1.1  
**状态：** 项目规划稿（技术架构与 0.1.0 范围修订）  
**修订日期：** 2026-12-30  
**修订性质：** 根据技术评审，冻结首版技术选型，明确 Writer 编辑模型、OOXML 原始块保留、0.1.0 功能范围、安全门槛与工期估算；不改变项目使命、治理与许可证决策。  
**项目名称：** QuietOffice  
**项目定位：** 纯净、轻量、离线优先的开源桌面办公套件  
**治理模式：** Owner 主导，社区贡献  
**代码托管：** GitHub  
**许可证倾向：** Apache License 2.0  

---

## 1. 项目概述

### 1.1 项目使命

QuietOffice 致力于打造一款纯净、可靠、尊重隐私的开源办公软件。

我们相信办公软件应该服务于用户，而不是通过广告消耗用户的注意力，或通过订阅机制限制用户的自由。

- 不含广告
- 不强制订阅
- 不强制账号
- 不进行不必要的网络连接
- 用户拥有并掌握自己的文档

**英文使命声明**

> QuietOffice aims to provide a clean, reliable, privacy-respecting, and open-source office suite.
>
> We believe office software should serve users, not monetize their attention or restrict their freedom.
>
> No advertisements. No mandatory subscriptions. No forced accounts. No unnecessary network connections.
>
> Your documents belong to you.

### 1.2 项目定位

QuietOffice 是一款面向个人、学生、自由职业者和中小企业的桌面办公套件。项目优先提供常用办公能力、稳定的本地文件处理和清晰的隐私边界，而不是一开始追求全面替代 Microsoft Office 或 WPS Office。

| 维度 | 规划 |
|---|---|
| 产品类型 | 桌面办公套件 |
| 目标用户 | 个人、学生、自由职业者、中小企业 |
| 产品理念 | 纯净、轻量、可信赖 |
| 运行方式 | 本地优先、离线可用 |
| 文件格式 | DOCX、XLSX、PPTX |
| 开源模式 | 开放源码、公开开发 |
| 商业模式 | 自愿捐赠、可选技术服务 |
| 核心竞争力 | 用户控制权、文件安全、无干扰 |

### 1.3 竞争定位

项目不以功能数量超过所有竞品为目标，而是提供一个尊重用户选择权的替代方案。

| 产品 | 主要优势 | QuietOffice 的差异化方向 |
|---|---|---|
| WPS Office | 功能丰富、生态成熟 | 无广告、无会员体系 |
| Microsoft Office | 专业功能、格式兼容 | 无强制订阅、本地优先 |
| LibreOffice | 开源、功能完整 | 更克制的产品范围与体验 |
| ONLYOFFICE | OOXML 兼容、现代界面 | 默认离线、无遥测 |
| FreeOffice | 轻量、免费 | 开放源码、开放治理 |

以上为项目定位参考，不代表对竞品全部功能、许可或隐私实践的完整审计结论。

---

## 2. 项目治理

### 2.1 治理模式：Owner-led Open Source

QuietOffice 采用 **Owner 主导、社区贡献** 的治理模式。

#### Owner（项目创建者）

负责：
- 确定项目方向和产品原则。
- 管理仓库及核心权限。
- 审核重要架构变更。
- 管理正式版本发布。
- 任命或撤销维护者。
- 对许可证、安全政策和产品原则的重大变更作最终决定。

#### Maintainer（维护者，项目发展后逐步设置）

负责：
- 维护指定模块。
- 审核相关 Pull Request。
- 维护测试和文档。
- 协助处理 Issue 和版本发布。

#### Contributor（贡献者）

可以：
- 提交 Issue 和功能建议。
- 提交 Pull Request。
- 编写文档和测试。
- 修复 Bug。
- 参与技术讨论。

#### User / Reporter（用户与问题报告者）

可以使用软件、反馈体验、报告问题并参与社区讨论。

初期由 Owner 一人维护即可，不必为了形式过早建立委员会或复杂治理机构。

### 2.2 权限分级

| 角色 | 权限建议 |
|---|---|
| Owner | 全部仓库管理权限 |
| Maintainer | 指定模块维护、PR 审核 |
| Contributor | 提交代码和文档 |
| Reporter | 提交问题和建议 |
| User | 使用软件、反馈体验 |

随着项目发展，可以按模块设置 Writer、Sheets、Slides、Build & CI、Documentation 等维护者。仓库管理员权限应谨慎授予。

### 2.3 重要决策制度

1. 一般 Bug 修复：由 Owner 或对应模块维护者审核。
2. 新功能：先进行 Issue 或设计讨论，再实施。
3. 架构、许可证、安全和产品原则变更：由 Owner 最终确认，并记录公开决策理由。

重要技术决策使用 Architecture Decision Record（ADR）记录，建议目录：

```text
docs/decisions/
    ADR-0001-project-architecture.md
    ADR-0002-writer-editing-model.md
    ADR-0003-ooxml-preservation.md
    ADR-0004-network-policy.md
    ADR-0005-license-policy.md
    ADR-0006-file-parsing-security.md
```

---

## 3. 许可证与知识产权

### 3.1 项目许可证：Apache License 2.0

项目倾向采用 Apache License 2.0（Apache-2.0）。

该许可证通常允许个人和企业免费使用、修改、分发源码及二进制版本，也允许基于项目开发商业衍生产品，并包含明确的专利授权条款。

需要明确：Apache 2.0 是宽松许可证，不要求衍生作品必须继续开源。因此，第三方可以在遵守许可证条件的前提下，将 QuietOffice 用于闭源商业产品。

许可证全文应使用 Apache Software Foundation 发布的标准文本，不应自行改写。

### 3.2 贡献者规范：DCO

初期建议采用 Developer Certificate of Origin（DCO），暂不引入复杂的 CLA 流程。

贡献者通过以下方式在提交记录中添加签署信息：

```bash
git commit -s -m "feat(writer): add paragraph formatting"
```

项目应在 CONTRIBUTING.md 中说明 DCO 的含义及提交要求。若未来需要重新授权、双重授权或特殊商业授权，再重新评估 CLA。

### 3.3 第三方依赖许可证管理

项目自身采用 Apache 2.0，不代表所有依赖、字体、图标和资源也自动采用 Apache 2.0。

建立 `THIRD_PARTY_LICENSES.md`，逐项记录依赖名称、版本、用途、许可证、来源和分发方式。

重点审查：
- Qt 各模块的具体许可条件。
- ZIP 库及 XML 相关依赖。
- 静态链接与动态链接的许可义务。
- 第三方字体、图标、图片和示例文档的授权。
- 第三方代码修改后的归属和通知义务。

`NOTICE` 文件用于保留确有需要的上游 NOTICE 和归属声明，不应机械地创建无内容声明。

---

## 4. GitHub 仓库规划

### 4.1 主仓库

建议仓库名称：

```text
QuietOffice
```

建议仓库地址格式：

```text
https://github.com/<owner>/QuietOffice
```

建议仓库设置：
- Public
- Apache-2.0
- C++
- Qt
- Windows
- README、License、Topics 完整

**建议仓库描述**

> A clean, lightweight, offline-first open-source office suite. No ads. No subscriptions. Your documents belong to you.

### 4.2 推荐目录结构

```text
QuietOffice/
│
├── .github/
│   ├── ISSUE_TEMPLATE/
│   │   ├── bug_report.yml
│   │   ├── feature_request.yml
│   │   └── config.yml
│   ├── workflows/
│   │   ├── build-windows.yml
│   │   ├── test.yml
│   │   ├── fuzz-linux.yml
│   │   └── code-quality.yml
│   ├── CODEOWNERS            # 0.1.0 后
│   ├── CONTRIBUTING.md
│   └── PULL_REQUEST_TEMPLATE.md
│
├── cmake/
│
├── docs/
│   ├── product/
│   │   ├── vision.md
│   │   ├── principles.md
│   │   └── roadmap.md
│   ├── architecture/
│   │   ├── overview.md
│   │   ├── modules.md
│   │   └── decisions/
│   ├── development/
│   │   ├── build.md
│   │   ├── testing.md
│   │   └── coding-style.md
│   ├── compatibility/
│   └── security/
│
├── src/
│   ├── core/
│   ├── ooxml/
│   ├── writer/
│   ├── sheets/
│   ├── slides/
│   ├── ui/
│   └── app/
│
├── tests/
│   ├── unit/
│   ├── integration/
│   ├── compatibility/
│   ├── security/
│   └── fixtures/
│
├── third_party/
│   ├── README.md
│   └── licenses/
│
├── fuzz/
│   ├── fuzz_zip_reader.cpp
│   ├── fuzz_xml_scanner.cpp
│   └── fuzz_docx_package.cpp
│
├── resources/
│   ├── icons/
│   ├── themes/
│   └── translations/
│
├── scripts/
│
├── CMakeLists.txt
├── CMakePresets.json
├── LICENSE
├── NOTICE
├── README.md
├── SECURITY.md
├── CODE_OF_CONDUCT.md
├── CONTRIBUTING.md
├── THIRD_PARTY_LICENSES.md
└── .gitignore
```

目录可随实现演进调整，不应为了完全匹配规划而提前创建大量空目录。

### 4.3 分支管理

初期采用精简分支策略：

- `main`：保持可构建、可测试，代表当前稳定开发主线。
- `feature/*`：新功能开发。
- `fix/*`：Bug 修复。
- `docs/*`：文档修改。
- Release Tag：标记正式版本，例如 `v0.1.0`、`v0.2.0`、`v1.0.0`。

初期无需强制建立 `develop` 分支。即使由一个人开发，也建议通过 Pull Request 合并重要改动，以保留审查记录和 CI 结果。

### 4.4 仓库安全设置

建议逐步启用：
- `main` 分支保护或 Rulesets。
- 禁止 Force Push 和删除主分支。
- 合并前要求 CI 检查通过。
- CODEOWNERS。
- 适用情况下启用 Secret Scanning。
- Dependabot 或其他依赖更新审查。
- SECURITY.md。
- 正式版本使用 Release Tags。

具体功能可用性取决于 GitHub 计划、仓库设置和功能支持情况。

---

## 5. 社区贡献制度

### 5.1 Issue 标签

建议初期使用：

| 标签 | 用途 |
|---|---|
| `bug` | 软件缺陷 |
| `feature` | 新功能 |
| `enhancement` | 功能改进 |
| `compatibility` | 文件兼容问题 |
| `performance` | 性能问题 |
| `security` | 安全相关问题 |
| `documentation` | 文档问题 |
| `good first issue` | 适合新贡献者 |
| `help wanted` | 需要社区协助 |
| `wontfix` | 暂不计划处理 |

模块标签建议使用 `area:writer`、`area:sheets`、`area:slides`、`area:ooxml`、`area:core`。

### 5.2 Pull Request 要求

PR 应尽可能说明：
1. 修改目的。
2. 具体修改内容。
3. 是否涉及文档格式。
4. 是否影响文件兼容性。
5. 是否增加第三方依赖。
6. 测试结果。
7. 必要时附上界面截图或测试样本说明。

推荐提交信息格式：

```text
feat(writer): add paragraph formatting
fix(ooxml): preserve unknown package parts
fix(sheets): correct formula reference parsing
docs: update build instructions
test(writer): add docx roundtrip tests
refactor(core): simplify recovery service
```

### 5.3 行为准则

建议采用成熟的 Contributor Covenant 行为准则，并在仓库中明确：
- 欢迎不同技术背景的贡献者。
- 不允许骚扰、歧视和人身攻击。
- 技术讨论应基于证据。
- 不因新手经验不足而嘲讽。
- 对不同意见保持尊重。

---

## 6. 产品原则

建议将以下原则作为 QuietOffice 的长期产品底线，记录在 `docs/product/principles.md`。

| 编号 | 原则 | 具体约束 |
|---|---|---|
| 01 | No Ads | 永不加入广告 |
| 02 | No Subscription | 不强制订阅 |
| 03 | No Account | 基础功能不要求账号 |
| 04 | No Telemetry | 不收集遥测数据 |
| 05 | Offline First | 默认离线工作 |
| 06 | No Forced AI | 不捆绑 AI |
| 07 | User Data Ownership | 用户掌握文档 |
| 08 | No Artificial Limits | 不人为限制基础功能 |
| 09 | No Silent Data Loss | 不静默丢失数据 |
| 10 | Open Development | 公开开发过程 |

### 6.1 可选联网功能的边界

未来可能出现云同步、AI 助手、在线模板、自动更新等需求。若项目决定增加，应满足：
1. 默认关闭或在首次使用时明确征求用户同意。
2. 用户主动启用。
3. 清楚说明数据流向和处理方。
4. 不影响基础离线功能。
5. 不因拒绝联网而损失已有本地功能。
6. 不引入广告或强制订阅。

### 6.2 隐私和安全

隐私策略分为三个层面：

- **应用层：** 默认不主动联网、不收集遥测、不上传文档。
- **依赖层：** 审查第三方库是否包含网络功能。
- **分发层：** 检查安装程序、更新器和发布流程。

不链接 QtNetwork 是一种技术约束，但不能单独证明软件完全不联网。正式发布前应结合依赖审计、网络监测和防火墙测试验证。

---

## 7. 技术架构

### 7.1 技术选型（0.1.0 冻结）

| 领域 | 冻结选择 | 说明 |
|---|---|---|
| 编程语言 | C++20 | MSVC 2022 构建 |
| 桌面框架 | Qt 6.12.0 LTS | 动态链接；初始化时核对最新补丁与开源版本获取方式 |
| UI | Qt Widgets | 第一版使用菜单 + 工具栏，不先造 Ribbon 框架 |
| 构建系统 | CMake | 使用预设配置，Windows x64 首发 |
| 文档格式 | OOXML（0.1.0 仅 DOCX） | 以原始 OOXML Package 为保存基准 |
| ZIP | minizip-ng 4.2.2 | zlib 许可证；支持 ZIP 读写与 ZIP64 |
| XML | QXmlStreamReader / QXmlStreamWriter | 语义解析；原始字节范围由独立字节偏移扫描器定位 |
| 测试 | Qt Test | 单元、集成与 Round-trip 测试 |
| Fuzz | Linux/Clang + ASan + UBSan + libFuzzer | 独立 Fuzz CI Job，不要求 MSVC 提供 UBSan/libFuzzer |
| 原子保存 | QSaveFile | 备份、恢复快照与失败处理由 FileStore 负责 |
| PDF 生成 | QPdfWriter | 仅用于 P4 的 PDF 导出，0.1.0 不做 |
| 首发平台 | Windows x64 | Windows 10/11 |

依赖版本固定到明确的 Release Tag 或 Commit，并记录在 `THIRD_PARTY_LICENSES.md` 与依赖清单中。Qt 使用动态链接，正式分发前按 ADR-0005 核对 LGPLv3 义务；0.1.0 不查找、不链接 `Qt6::Network`，不引入在线服务依赖。

### 7.2 分层架构与依赖方向

箭头表示依赖方向，不表示运行时的上下层关系：

```text
app / 组合根（MainWindow、TabManager、DocumentFactory）
 ├──► editors：writer_editor（后续 sheets_editor、slides_editor）
 │        ├──► 对应引擎（writer_core 等）
 │        └──► ui_shared（主题、图标、通用对话框）
 └──► codecs / engines
          ├──► writer_core / sheets_core / slides_core
          ├──► ooxml（Package、XML 辅助、关系、字节偏移扫描）
          └──► core（Error/Result、FileStore、Recovery）

ooxml ──► core（仅通用基础设施；不依赖任何具体文档引擎）
writer_core ──► core + ooxml + Qt Gui（QTextDocument）
writer_editor ──► writer_core + ui_shared + Qt Widgets
```

依赖规则：

- `core` 不依赖 OOXML，不知道 DOCX/XLSX/PPTX 的存在，只依赖 Qt Core。
- `ooxml` 不依赖任何具体文档引擎，不依赖 Qt Widgets。
- 文档引擎（`writer_core` 等）不依赖 Qt Widgets；Writer 引擎为 `QTextDocument` 使用 Qt Gui。
- 编辑器控件（`writer_editor` 等）只依赖对应文档接口与 `ui_shared`，不解析 ZIP/XML，不直接决定最终文件内容。
- Codec 依赖对应文档模型与 `ooxml`。
- `qo_app` 是唯一组合根，负责创建具体文档和编辑器；禁止模块间循环依赖。
- 第一版不创建空的 Sheets/Slides target；后续按同一模式新增。

### 7.3 CMake Target 边界

| Target | 职责 | 允许依赖 |
|---|---|---|
| `qo_core` | `Error/Result`、`FileStore`、恢复服务、通用类型 | Qt Core |
| `qo_ooxml` | ZIP Package、关系与内容类型、XML 辅助、字节偏移扫描器 | `qo_core`、Qt Core、minizip-ng |
| `qo_writer_core` | `DocxDocument`、`DocxBlockMap`、`DocxCodec`、能力检测、块数据 | `qo_core`、`qo_ooxml`、Qt Gui |
| `qo_ui` | 图标、主题、通用对话框 | Qt Widgets |
| `qo_writer_editor` | Writer 编辑器控件、只读块渲染、交互保护区 | `qo_writer_core`、`qo_ui`、Qt Widgets |
| `qo_app` | 主窗口、标签页、工厂、模块装配 | 各 engine/editor、`qo_ui`、Qt Widgets |

禁止出现：`qo_core → qo_ooxml`、`qo_ooxml → qo_writer_*`、`qo_writer_core → Qt Widgets`、`qo_writer_editor` 直接解析 XML/ZIP、各引擎之间相互依赖。`qo_sheets_core` / `qo_sheets_editor`、`qo_slides_core` / `qo_slides_editor` 等 target 在对应阶段再创建。

### 7.4 Writer 编辑模型（0.1.0 最终决策）

0.1.0 采用 **`QTextDocument` 作为受支持内容的实际编辑模型**，不在首版引入完整独立的 Writer 文档模型。原因是 0.1.0 的段落、字符格式、对齐与单级列表均可由 `QTextDocument` 承载；独立模型 + 适配层会增加约 20%–35% 的初期工作量与双状态同步成本，其收益要到 P4 及以后才会体现。未来若表格/修订/复杂布局证明需要独立模型，应在 `DocxDocument` 接口后替换，而不是让应用层和界面层跟着重构。

组件职责：

- `DocxDocument`：对外统一文档接口（打开、编辑、保存、只读内容访问、导出），隔离 `QTextDocument` 实现细节。
- `DocxBlockMap`：记录 `word/document.xml` 顶级块顺序、原始 XML 字节、原始字节范围、块类型、能力检测结果、脏标记和跨块关联信息。
- `EditableBlock`：使用 `QTextDocument` 表达 0.1.0 支持编辑的段落/列表内容。
- `ReadOnlyBlock`：表达不支持编辑但可安全解析显示的内容（如简单表格、图片、域缓存结果）或占位区域。
- `DocxCodec`：负责 DOCX 解析、能力检测、可编辑块转换、修改块序列化与原始块回填；不依赖任何 UI 控件。

数据流：

```text
Original DOCX Package
        │
        ▼
   DocxCodec / DocxBlockMap（原文切片 + 能力检测 + 脏标记）
        │
        ├──► EditableBlock ──► QTextDocument ──► 编辑器控件
        └──► ReadOnlyBlock ──► 只读渲染/占位

保存：
脏块 ──► DocxCodec 序列化为 OOXML 片段 ──► 替换原始范围
干净块 / 未支持块 ──► 直接复制原始 XML 字节
        │
        ▼
   OOXML Package（其余部件逐字节保留）
```

约束：

- 文档的最终数据来源是 `DocxBlockMap` 中的原文块与脏块命令结果，编辑器控件不是最终文件内容的决定者。
- `QTextDocument` 只负责受支持内容的编辑与显示，不负责生成完整 DOCX，也不承担无法安全编辑内容的序列化。
- 编辑器只能通过文档命令修改可编辑块；只读块不得被命令或快捷键修改。
- 无法安全编辑或无法可靠展示的内容，保留原始 XML，并按第 7.6 节进入只读或占位策略；不得静默删除。

### 7.5 Sheets 与 Slides 模型（后续阶段）

**Sheets**（P5）：使用 `QTableView` 和独立数据模型；公式引擎独立实现并独立测试，逐步支持 tokenizer、parser、AST、evaluator 和依赖关系管理。

**Slides**（P6）：使用独立幻灯片模型；通过 `QPainter` 实现基础渲染，先支持文本框、形状、图片和基础布局。

两者不在 0.1.0 范围内；其能力检测与原文保留策略在进入对应阶段前通过 ADR 细化。

### 7.6 OOXML 原始内容保留与只读策略

原始内容保留是 QuietOffice 兑现原则 09（No Silent Data Loss）的核心机制。单纯保留未编辑的部件不足以保护正文：DOCX 的正文通常集中在 `word/document.xml`，一次整部件重写就可能丢失同部件中的书签、批注锚点、域、修订、内容控件或未知扩展。

#### 7.6.1 DOCX 顶级块保留（0.1.0 硬门槛）

针对 `word/document.xml`：

- 保留原始 XML 字节，识别正文顶级 `w:p` 和 `w:tbl`。
- 为每个顶级块记录原始起止字节范围、原始内容和块顺序；未修改块保存时直接复制原始字节。
- 修改块只重新生成对应块的 OOXML，并替换原始数据中的对应字节范围；未修改区域与根元素保持原始字节。
- 不允许先解析成 DOM、再整部件序列化回写来冒充字节保留。
- `QXmlStreamReader` 负责语义解析；原始字节范围由独立的字节偏移 XML 扫描器定位（`QXmlStreamReader` 本身不提供字节偏移）。
- 不把 `QTextDocument` 当作完整 Word 文档模型；保存逻辑只走 `DocxCodec` 的块回填路径。

#### 7.6.2 块级能力检测与只读策略

顶级块原文保留不等于可以安全编辑块内部所有内容。一个段落内部可能存在复杂域、修订或内容控件；即使能保留整段原始字节，也不能在不理解结构的情况下修改其中文字。因此必须在进入编辑状态之前完成能力检测，而不是保存时才发现丢失内容。

| 内容情况 | 处理策略 |
|---|---|
| 已支持的普通段落、单级列表 | 允许编辑 |
| 段落内部含未支持结构（如修订、复杂域、内容控件、未知扩展） | 整段只读，原文保留 |
| 简单表格（普通行列结构、普通文本单元格、基本行列布局） | 只读显示，原文保留 |
| 复杂表格（合并单元格、嵌套表格、复杂边框/样式、未知结构） | 只读或占位显示，原文保留 |
| 常见安全解析的嵌入图片及有效关系 | 只读显示，原文保留 |
| 域 | 安全时显示已有缓存结果，不允许更新 |
| 书签、批注锚点、修订、内容控件、跨块关联结构 | 相关范围只读；无法确定影响边界时整篇只读 |
| 未知 XML 扩展 | 保留原始数据，显示占位区域或只读内容 |
| 跨多个块且影响范围无法可靠确定的未知结构 | 整篇文档只读 |

- 只读显示不得改变原始 XML，也不得把只读内容重新序列化为简化版本。
- 只读内容通过编辑器中的只读控件或独立渲染层展示，不强行塞入可编辑的 `QTextDocument` 内容，也不能被跨边界删除、剪切或覆盖。
- 能力检测必须覆盖 `document.xml` 及其关系文件、关联部件和跨块结构，不能只检查单个 `w:p`。
- 若 POC 证明只读表格/图片显示成本过高，可先退回占位区域，保留“不丢数据”主线；不得为了界面效果牺牲安全策略。

#### 7.6.3 后续模块的统一 Capability Scanner（预留）

XLSX 和 PPTX 不能简单照搬 DOCX 的块策略，应建立统一的能力检测器，在编辑前扫描 Package 并生成能力报告：

- **XLSX**：工作簿级（宏、外部链接、数据连接、数据模型、定义名称、透视表缓存等）；工作表级（单元格、公式、合并区域、条件格式、数据验证、绘图关系等）；其他部件（批注、嵌入对象、扩展列表及未知关系）。影响整个工作簿的功能应整本只读；只影响单个工作表时可锁定该工作表，前提是其他工作表的编辑不会改写受影响的共享部件。
- **PPTX**：演示文稿级（主题、母版、版式、嵌入对象）；幻灯片级（形状、组合形状、SmartArt、图表、动画、切换、备注等）；关系级（图片、媒体、外部链接、OLE 对象等）。目标幻灯片含不支持元素时保留对应原始 XML，并禁止不安全的编辑操作。

原则：**先判断能不能安全修改，再允许进入编辑状态。** 0.1.0 不实现 XLSX/PPTX 编辑，此策略在对应阶段开始前通过 ADR 细化。

### 7.7 文件保存与恢复

- **原子保存**：使用 `QSaveFile` 写入临时文件后原子提交；`QSaveFile` 只负责原子性，不自动提供历史备份，历史备份与恢复快照由 `FileStore` 独立实现。
- **保存前备份**：更新原文件前保留一份 `.bak`；保存失败或中断时原文件保持不变。
- **恢复快照**：对存在未保存修改的文档定时写入完整恢复快照（应用数据目录下的恢复目录，不修改原文件）；下次启动发现未正常关闭留下的快照时，明确提示用户恢复或丢弃。
- **完整性检查**：提交前验证新包可重新读取、必要部件与关系完整、脏块序列化结果可解析；校验失败不得覆盖原文件。
- **不支持内容的处理**：保存前再次检查块状态；若某块无法安全序列化或无法保留，阻止保存并说明原因，提供另存为或导出可保留内容的选项；不得自动修复后覆盖原文件。
- **已保存状态的恢复**：保存成功后清除脏标记并清理对应恢复快照；自动保存/恢复快照不得清除“未保存”标记。
- **未正常关闭**：编辑中进程被强制结束，重新启动后应能检测恢复快照并恢复到最后一次快照内容。

---

## 8. 开发路线与版本计划

### 8.1 阶段规划

| 阶段 | 内容 | 时间（单人全职） | 退出/备注 |
|---|---|---|---|
| P0 | 项目初始化：仓库、许可证、最小文档、CMake、Windows CI、依赖冻结 | 1–2 周 | 干净构建可运行 |
| P1 | 技术验证 POC：Package、字节偏移扫描、`w:p`/`w:tbl` 块保留、替换一个段落、SHA-256、Word/WPS 复核 | 1–2 个月 | POC 不通过不进入完整编辑器开发 |
| P2 | Writer 内部 Alpha：DocxDocument/DocxBlockMap/DocxCodec、能力检测、段落格式、单级列表、只读表格/图片、保存与恢复 | 累计 3–4 个月 | 仅内部/小范围测试，不公开宣称可用 |
| P3 | Writer 0.1.0 产品预览：兼容性/安全回归、Fuzz、安装包、30 份样本、外部试用 | 累计 7–10 个月 | 0.1.0 Preview |
| — | 0.1.0 后 6–8 周市场验证门（Go/No-Go） | 6–8 周 | 未达标先分析原因，不盲目扩张 Sheets/Slides |
| P4 | Writer 0.2 功能扩展（通过 Go/No-Go 后）：表格/图片编辑、页眉页脚、页面布局、页码、PDF 导出 | 视验证结果另估 | 原 v1.0 的“Writer 完善”后置到这里 |
| P5 | Sheets MVP | 视 P4 情况另估 | XLSX、公式、工作表 |
| P6 | Slides MVP | 视 P5 情况另估 | PPTX、画布、放映 |
| P7 | 稳定化与 1.0 | 另估 | 兼容性、性能、安全、正式版 |

说明：上表时间是规划区间，不是交付承诺。P2 的 3–4 个月与 P3 的 7–10 个月均为**从项目启动起算的累计时间**；P1 的结论会用来校准后续估算。兼职（每周 15–20 小时）达到 0.1.0 产品预览约需 14–20 个月。若缺少 Qt/OOXML 经验，按 1.5–2 倍预留。

### 8.2 0.1.0 定位

QuietOffice 0.1.0 定位为 **Windows x64 平台的 DOCX 有限编辑预览版**，目标不是实现完整 Word 兼容性，而是验证以下核心价值：

- 能够打开常见 DOCX 文件。
- 能够编辑受支持的普通内容。
- 能够保留未修改的原始内容。
- 能够安全保存，不静默破坏不支持的内容。
- 能够完成简单文档的日常文字编辑。

0.1.0 应明确标注为预览版，不应宣传为成熟办公套件或全面替代品。

### 8.3 0.1.0 支持范围

**A. 普通段落编辑**

- 新建、打开和保存 DOCX。
- 插入、删除和替换普通文字。
- 粗体、斜体、下划线。
- 字体名称和字号。
- 左对齐、居中、右对齐。
- 普通段落的基本格式。

**B. 简单列表编辑**

- 单级无序列表。
- 单级有序列表。
- 列表项文字编辑。
- 列表项增加和删除。
- 不支持多级列表、自定义复杂编号格式和复杂列表继承。

**C. 只读内容显示**

- 简单表格只读显示（普通行列结构、普通文本单元格、基本行列布局）。
- 常见嵌入图片只读显示（安全解析且关系有效）。
- 能够安全解析的域缓存结果只读显示。
- 对无法可靠显示的内容提供占位区域。
- 表格和图片在 0.1.0 中不提供编辑能力。

**D. 文件保留和安全**

- 未修改顶级内容块保留原始 XML 字节。
- 未支持内容不得静默丢失。
- 对无法安全编辑的内容实施只读保护。
- 使用原子保存，保存失败不破坏原文件。
- 提供基本崩溃恢复能力。
- 执行 ZIP/XML 安全限制和 Fuzz 测试。

### 8.4 0.1.0 明确不支持

| 功能 | 处理方式 |
|---|---|
| 复杂表格编辑 | 不支持，只读或占位，原文保留 |
| 图片编辑、裁剪、旋转、环绕、浮动定位 | 不支持，只读或占位，原文保留 |
| SmartArt、图表、复杂绘图对象编辑 | 不支持，占位并保留原始数据 |
| 页眉页脚编辑 | 不支持，原文保留 |
| 复杂分页、分栏、页面布局编辑 | 不支持 |
| 修订编辑、批注编辑、域更新、内容控件编辑 | 不支持，相关范围只读 |
| 多级列表和复杂编号系统 | 不支持 |
| 旧版 `.doc`、`.xls`、`.ppt` | 不支持 |
| `.docm`、`.xlsm`、`.pptm`、VBA/宏 | 不支持 |
| XLSX、PPTX 编辑 | 不属于 0.1.0 |
| PDF 阅读、编辑、导出 | 不支持；导出延后至 P4 |
| 云同步、在线协作、在线模板、AI | 不支持 |

### 8.5 0.1.0 验收条件

以下指标全部满足才能发布 0.1.0：

| 验收项目 | 退出条件 |
|---|---|
| 构建 | Windows x64 Release 构建成功 |
| 启动 | 干净 Windows 环境启动成功 |
| DOCX 测试集 | 至少 30 份真实、合法、可分发测试文档 |
| 打开保存 | 支持范围内段落和简单列表用例全部通过 |
| 只读显示 | 简单表格和图片只读显示用例通过 |
| 原始块保留 | 未修改顶级内容块 SHA-256 全部一致（原始字节一致，而非“看起来相同”） |
| 未知内容 | 未支持块不得出现静默丢失 |
| 保存安全 | 保存失败不破坏原文件，`.bak` 可用 |
| 崩溃恢复 | 恢复测试通过 |
| 外部兼容 | 输出文件可被 Microsoft Word 和 WPS 打开 |
| CI | 全部通过 |
| 严重缺陷 | 未解决的 P0/P1 数据安全缺陷为 0 |
| 安全 | 达到第 9 章 ZIP/XML 安全限制与 Fuzz 门槛 |
| 网络 | 发布二进制不链接 QtNetwork |

### 8.6 发布策略

- P0 完成后即可公开仓库，但在 0.1.0 预览前不宣称可替代现有办公软件。
- 0.1.0 Preview 公开发布；之前只做内部/小范围 Alpha。
- 每个里程碑以可构建、可测试、可验证的成果为准，不为赶版本号牺牲文件安全和质量。
- 0.1.0 预览后先进行 6–8 周市场验证（见 10.4），再决定是否进入 P4。

---

## 9. CI、测试与质量保证

### 9.1 GitHub Actions 工作流

| 工作流 | 触发条件 | 任务 |
|---|---|---|
| Windows Build | PR、Push | Windows x64 编译程序 |
| Unit Tests | PR、Push | 单元测试 |
| Integration Tests | PR、Push | 集成与 Round-trip 测试 |
| Linux Fuzz CI | PR、Nightly、Release | Clang + ASan + UBSan + libFuzzer；正式 Fuzz 基线 |
| Code Quality | PR | 格式和静态检查 |
| Release Build | Tag | 正式构建、依赖检查 |
| Dependency Review | 依赖变化 | 依赖与许可证审查 |

第一版优先支持 Windows x64。待产品稳定后再扩展 Linux 和 macOS；Linux/Clang 目前只用于 Fuzz 基线，不代表 Linux 桌面版发布。

### 9.2 测试目录

```text
tests/fixtures/
├── docx/
│   ├── basic/
│   ├── formatting/
│   ├── tables/
│   ├── images/
│   ├── headers_footers/
│   ├── numbering/
│   ├── fields_comments_revisions/
│   └── unknown_features/
├── xlsx/                 # 后续阶段启用
└── pptx/                 # 后续阶段启用

fuzz/
├── fuzz_zip_reader.cpp
├── fuzz_xml_scanner.cpp
├── fuzz_docx_package.cpp
└── corpus/
```

测试样本应由项目自行创建，或确认具有合法使用和分发权。不得未经授权将用户私人文档放入公开仓库。

### 9.3 核心测试类别

| 测试类型 | 目标 |
|---|---|
| Unit Test | 类、函数和算法正确性 |
| Round-trip Test | 打开、保存、重开后的内容正确性 |
| Block Preservation Test | 修改一个顶级块后，未修改块的原始 XML 字节（SHA-256）保持不变 |
| Compatibility Test | 与 WPS、Microsoft Office、LibreOffice 的互操作（自动回归 + 发布前人工复核） |
| Fault Injection | 保存失败、进程崩溃、文件损坏等情况 |
| Unknown Part Preservation Test | 打开含未知部件的文档，修改一个已支持内容并保存，验证未知部件及其关系得到保留 |
| Security Input Test | ZIP 炸弹、路径穿越、XML 深度、损坏中央目录、非法关系等异常输入 |

**Block Preservation Test 与 Unknown Part Preservation Test** 是项目的核心数据安全测试，必须在 0.1.0 前成为发布阻断项，而不能只作为后续增强。

### 9.4 Fuzz 测试与工具链

项目必须建立独立的 **Linux/Clang Fuzz CI Job**，作为正式 Fuzz 环境：

- 工具链：Clang + AddressSanitizer（ASan）+ UndefinedBehaviorSanitizer（UBSan）+ libFuzzer。
- 目标：`fuzz_zip_reader`（ZIP 读取与解压）、`fuzz_xml_scanner`（XML 字节扫描与结构解析）、`fuzz_docx_package`（DOCX Package 结构与关系解析）。
- 每个 Fuzz Target 应有独立入口和种子语料；语料与崩溃样本纳入 `fuzz/corpus` 或回归测试集。

门槛：

- PR CI：每个 Target 至少运行 60 秒。
- Release 前：每个 Target 至少连续运行 1 小时。
- 不允许未解决的崩溃、越界访问、Use-After-Free 和未定义行为。
- 所有发现的崩溃样本必须加入回归测试集。

Windows MSVC CI 负责常规功能测试和适用的 AddressSanitizer 检查，**不要求 MSVC 提供 UBSan 或 libFuzzer**。可增加 Windows clang-cl Fuzz Job 作为补充，但不得替代 Linux/Clang 基线。

### 9.5 ZIP/XML 初始安全限制

办公软件直接处理用户提供的 ZIP/XML 文件，输入不可视为可信数据。0.1.0 采用以下初始安全阈值：

| 项目 | 初始限制 |
|---|---|
| 输入 DOCX 文件 | 128 MiB |
| ZIP Entry 数量 | 10,000 |
| 解压后总大小 | 512 MiB |
| 单个解压部件 | 128 MiB |
| 压缩比 | 超过 100:1 时拒绝或要求明确确认 |
| XML 单部件大小 | 64 MiB |
| XML 最大嵌套深度 | 128 |
| 单元素属性数量 | 256 |
| 单文本节点大小 | 16 MiB |

- 上述参数通过至少 30 份真实 DOCX 样本做兼容性校准；30 份样本不能证明安全性充分。
- 阈值不是永久固定值；确有兼容性或安全依据时可通过 ADR 调整，但必须记录调整原因、真实样本测试结果、对资源消耗和拒绝服务风险的影响以及替代防护措施。
- 不得以兼容性为由取消 ZIP 解压总量、XML 深度和输入大小等基本资源限制。
- 超出限制或无法安全解析的文件应拒绝打开或进入明确只读状态；不得自动修复后覆盖原文件。

必须防护：ZIP 路径穿越、重复 Entry 名称、损坏的中央目录、CRC 错误、非法压缩方法、加密 ZIP、超限解压、XML DTD、外部实体、XML 深度攻击、异常关系引用、时间与空间资源耗尽。

### 9.6 QtNetwork 检查与 Qt LGPLv3 义务

**发布二进制不得链接 QtNetwork：**

- CMake 不查找、不链接 `Qt6::Network`。
- 使用 `dumpbin /dependents` 检查主程序和项目 DLL，检查最终安装目录中的 Qt DLL 与插件目录。
- 进行运行时网络监测并记入 Release Checklist。
- 不链接 QtNetwork 不能单独证明整个应用没有任何网络行为，还应检查其他依赖、插件和系统网络调用。

**Qt LGPLv3 动态链接义务（写入 ADR-0005）：**

- Qt 使用动态链接，不使用静态链接。
- 随安装包提供适用的 LGPLv3 许可证文本，保留 Qt 版权与许可证声明，标明 Qt 版本和使用的组件。
- 提供相应 Qt 源码获取方式；对修改过的 LGPL 组件提供相应修改源码。
- 用户能够使用自己修改过的 Qt 库重新运行应用；不得通过签名、加壳或技术措施阻止用户替换 Qt DLL。
- 提供必要的构建和重新链接说明；评估 LGPLv3 的安装信息义务并在正式分发前进行专业法律审查。
- 每次增加 Qt 模块时重新审查许可证。

### 9.7 发布产物

正式 Release 建议包含：
- 可执行安装包。
- ZIP 便携包（如提供）。
- SHA-256 校验值。
- 版本说明。
- 第三方许可证清单。
- 对应源码 Tag。
- Release Checklist（含 Fuzz、QtNetwork、安全与兼容性验收结果）。

---

## 10. 项目运营与市场验证

### 10.1 0.1.0 之前的运营范围

0.1.0 之前仅维护以下最小开源设施：

- GitHub Public 仓库。
- README、LICENSE、CONTRIBUTING、SECURITY。
- 产品原则、架构概览、Roadmap。
- 最小 CI（Windows 构建与测试、Linux/Clang Fuzz）。
- 基础 Issue 模板。

以下内容延后到 0.1.0 预览之后：官方网站、完整品牌系统、Gitee 镜像、完整社区模板、CODEOWNERS、GitHub Discussions、官方论坛、大规模宣传活动。`SECURITY.md` 必须在首次公开代码时提供。

### 10.2 风险：用户采用不足

QuietOffice 即使技术上实现成功，也不代表用户愿意迁移。需要在 POC、Alpha 和预览阶段验证：

- 用户是否真的在意无广告、无会员和无遥测。
- 用户是否愿意接受功能有限的 Writer。
- 文件兼容性是否满足真实工作需求。
- 用户是否愿意长期使用，而不仅是下载试用。

不应等到 7–10 个月后的 0.1.0 才第一次接触用户；POC 和内部 Alpha 阶段就应邀请 5–10 位目标用户试用并收集反馈。

### 10.3 风险：Owner 单点依赖（Bus Factor 1）

项目早期只有一个 Owner，存在明显风险：Owner 暂时无法维护时项目停滞、核心技术知识集中在一个人手中、版本发布依赖单人操作、关键账户或构建环境丢失影响发布。初期应至少做到：

- 代码公开托管，保留安全的离线仓库备份。
- 构建流程文档化，CI 自动化，发布流程可重复执行。
- 重要决策使用 ADR。
- 产品稳定后培养第二位 Maintainer。

### 10.4 0.1.0 Preview 后 Go / No-Go 市场验证门

0.1.0 发布后进行 6–8 周市场验证，初始目标如下：

| 指标 | 建议门槛 |
|---|---|
| 外部真实测试者 | ≥20 人 |
| 连续 4 周有使用行为的用户 | ≥10 人 |
| 支持范围内任务成功率 | ≥80% |
| 严重文件丢失事故 | 0 |
| 有意继续使用的用户 | ≥5 人 |
| 未解决 P0 数据安全问题 | 0 |

这些数字不是行业标准，而是项目初始决策阈值，可根据实际反馈调整。达到门槛后可进入 P4（Writer 0.2 功能扩展）；未达到门槛时，优先分析用户采用障碍，不直接扩张 Sheets 和 Slides。

### 10.5 品牌与渠道（0.1.0 之后）

以下仅作为 0.1.0 之后的候选方案，不作为 0.1.0 前置工作：

| 项目 | 候选方案 |
|---|---|
| 名称 | QuietOffice |
| 简称 | QO |
| 英文口号 | Quiet Office. Open Freedom. |
| 中文口号 | 安静办公，自由使用 |
| 主色 | 深蓝灰 |
| 辅助色 | 柔和绿色 |
| 界面 | 白色、浅灰、克制 |
| Logo | 简洁几何图形 |

Logo 不应直接仿用 Word、Excel、PowerPoint 的视觉标识，以避免品牌混淆。GitHub 始终是主仓库；Gitee 镜像、GitHub Discussions、官方网站（Home、Features、Download、Documentation、Roadmap、Contribute、Privacy）和社区论坛在产品获得真实用户后再逐步建设。

---

## 11. 可持续发展模式

基础办公功能永久免费，不通过广告或强制订阅变现。

可探索的收入来源：
1. **社区捐赠：** 用户自愿支持项目维护和开发成本。
2. **企业技术支持：** 部署、故障排查、技术咨询和维护支持。
3. **赞助与合作：** 接受个人、企业和社区组织赞助，但不改变产品原则。

Apache 2.0 允许第三方在遵守许可证条件的前提下开发商业衍生产品。项目应把长期竞争力建立在官方版本质量、社区品牌、用户信任和持续维护上，而不是依靠限制所有商业使用。

---

## 12. 首批项目文件清单

在正式公开仓库前，建议准备：

| 文件 | 优先级 |
|---|---|
| `README.md` | 必须 |
| `LICENSE` | 必须 |
| `NOTICE` | 按实际归属声明需要准备 |
| `CONTRIBUTING.md` | 必须 |
| `SECURITY.md` | 必须 |
| `docs/product/principles.md` | 必须 |
| `docs/architecture/overview.md` | 必须 |
| `docs/roadmap.md` | 必须 |
| `THIRD_PARTY_LICENSES.md` | 必须 |
| `docs/decisions/ADR-0001` ~ `ADR-0006` | 必须（随对应决策落地） |
| 基础 Issue 模板 | 必须 |
| `CODE_OF_CONDUCT.md` | 建议（首次公开后尽快补齐） |
| `CHANGELOG.md` | 建议 |
| 完整社区模板、`CODEOWNERS`、官网、Gitee、`FUNDING.yml` | 0.1.0 预览后 |

### README 首页建议内容

1. QuietOffice 名称和项目口号。
2. 项目简介。
3. No Ads、No Subscriptions、No Forced Accounts。
4. 当前开发状态。
5. 功能和路线图。
6. 构建说明。
7. 贡献方式。
8. 许可证和第三方依赖说明。

早期版本应诚实标注为开发中或预览版，不应暗示已经具备完整 Office 兼容能力。

---

## 13. 启动后前 30 天行动计划

30 天是第一阶段检查点，不是 POC 或 0.1.0 的完成承诺。P1 原始块保留 POC 预计需要 1–2 个月；30 天时应能完成“读取 → 定位 → 替换 → 验证”的最小链路。

### 第 1 周：开源项目初始化
- 创建 GitHub 仓库，设置 Apache 2.0。
- 建立 README、LICENSE、CONTRIBUTING、SECURITY 与最小产品原则、路线图。
- 建立 CMake 工程、Windows CI 与 Qt Test 最小用例。
- 确认 Qt 6.12.0 LTS、minizip-ng 4.2.2 的实际可用版本并记录依赖。

### 第 2 周：工程基础与 OOXML Package
- 配置 C++20、Qt、minizip-ng，建立 `qo_core`、`qo_ooxml`、`qo_writer_core` 等 target 边界。
- 实现 ZIP Package 读取与原始部件逐字节保留测试。
- 实现 `QSaveFile` 原子保存与 `FileStore` 骨架，编写保存失败不损坏原文件的测试。

### 第 3 周：字节偏移扫描与块映射
- 实现 `word/document.xml` 的语义解析与独立字节偏移扫描器。
- 定位顶级 `w:p` / `w:tbl` 的原始字节范围，建立 `DocxBlockMap` 初版。
- 构造含书签、批注锚点、域、修订、内容控件、表格、未知扩展的测试样本。

### 第 4 周：最小替换与验证
- 修改一个普通段落，仅替换对应范围的原始 XML。
- 保存新 DOCX，验证未修改块 SHA-256 一致、其他 ZIP 条目字节不变。
- 用 Microsoft Word 和 WPS 打开输出文件，记录第一轮 POC 结果与问题。
- 根据实际速度校准 P1 剩余工作与后续 0.1.0 工期；此时不开始做 UI 编辑器。

---

## 14. 风险与应对

| 风险 | 可能后果 | 应对策略 |
|---|---|---|
| OOXML 兼容不足 | 文档内容或格式变化 | 限定支持范围、30 份以上真实样本回归、外部软件复核 |
| 未知内容丢失 | 用户文件受损 | 顶级块原文切片、能力检测、只读/占位、回归测试 |
| 原始 XML 切片实现复杂 | Writer 进度延迟或 POC 失败 | P1 单独立项验证；POC 不通过不进入完整编辑器开发 |
| 块内部未知结构 | 编辑后内容损坏 | 块级能力检测、整段只读、跨块关系统计与整篇只读兜底 |
| 只读表格/图片展示成本失控 | 0.1.0 范围膨胀 | 设时间盒；必要时退回占位区域，优先保证不丢数据 |
| 解析器安全缺陷 | 崩溃、资源耗尽或安全漏洞 | ZIP/XML 限额、Linux/Clang Fuzz、ASan/UBSan、异常样本回归 |
| Word 分页复杂 | 显示与 Office 不一致 | 0.1.0 不做页面布局与 PDF；分阶段实现，不承诺完整兼容 |
| PPT 排版复杂 | 幻灯片布局偏差 | 后置到 Slides 阶段，先支持常用子集 |
| 公式引擎复杂 | 计算结果错误 | 后置到 Sheets 阶段，独立引擎、独立测试、逐步扩展 |
| 范围膨胀 | 项目长期无法交付 | 严格控制 0.1.0 范围；P4 扩展必须通过 Go/No-Go |
| 用户采用不足 | 产品没有真实使用价值 | POC/Alpha 即接触用户；0.1.0 后 6–8 周市场验证 |
| Owner 单点依赖（Bus Factor 1） | 项目维护中断 | 离线备份、CI、ADR、文档化发布流程、培养第二位 Maintainer |
| 维护资源不足 | 修复和发布停滞 | 优先 Writer、小步发布、逐步建立维护者 |
| 许可证不合规 | 分发和法律风险 | 依赖清单、Qt LGPLv3 动态链接 ADR、发布检查与法律审查 |

---

## 15. 最终项目决策总表

| 类别 | 决策 |
|---|---|
| 项目名称 | QuietOffice |
| 项目类型 | 开源桌面办公套件 |
| 治理模式 | Owner 主导，社区贡献 |
| 代码托管 | GitHub |
| 国内镜像 | Gitee，0.1.0 后视情况同步 |
| 许可证倾向 | Apache 2.0 |
| 贡献者规范 | 初期采用 DCO |
| 开发语言 | C++20 |
| 桌面框架 | Qt 6.12.0 LTS（动态链接） |
| UI | Qt Widgets |
| 构建系统 | CMake |
| ZIP | minizip-ng 4.2.2 |
| XML | QXmlStreamReader / QXmlStreamWriter + 字节偏移扫描器 |
| 测试 | Qt Test + Linux/Clang Fuzz |
| 原子保存 | QSaveFile（备份与恢复由 FileStore 负责） |
| 架构 | 模块化单体，严格 target 边界 |
| 文件格式 | OOXML（0.1.0 仅 DOCX） |
| 首发平台 | Windows x64 |
| 首发模块 | Writer |
| Writer 编辑模型 | QTextDocument + DocxBlockMap + DocxDocument 接口 |
| DOCX 保留策略 | 顶级 `w:p` / `w:tbl` 原始字节切片，未修改块 SHA-256 一致 |
| 0.1.0 支持范围 | 普通段落、基础字符/段落格式、单级列表；简单表格/图片只读显示 |
| 0.1.0 验收 | 30 份真实 DOCX、块保留、保存安全、崩溃恢复、Fuzz、QtNetwork 检查 |
| 0.1.0 工期估算 | 单人全职 7–10 个月；兼职每周 15–20 小时约 14–20 个月 |
| PDF 导出 | 0.1.0 不做，延后至 P4 |
| 第二模块 | Sheets（P5，Go/No-Go 后） |
| 第三模块 | Slides（P6） |
| 旧格式 | `.doc` / `.xls` / `.ppt` 不支持 |
| 宏 / AI / 云 / 协同 / PDF 编辑 | 不支持 |
| 联网策略 | 默认离线；0.1.0 不链接 QtNetwork |
| 广告 | 不加入 |
| 强制会员 | 不加入 |
| 遥测 | 不加入 |
| 收入方式 | 自愿捐赠、企业支持 |

---

## 16. 项目成功标准

QuietOffice 的成功不应仅用 GitHub Star 数量衡量。

建议关注三个方面：

### 技术可信赖
- 文档打开、编辑、保存稳定。
- 不静默丢失用户数据。
- 有持续运行的自动化测试。
- 兼容性问题有公开记录和修复过程。
- 0.1.0 阶段以第 8.5 节验收条件为硬门槛，并接受第 10.4 节的市场验证；不把“功能数量”当作成功。

### 理念可信赖
- 不加入广告。
- 不强制订阅或账号。
- 不收集遥测。
- 联网行为透明且由用户控制。
- 基础功能保持离线可用。

### 社区可信赖
- 公开开发过程。
- 贡献规则清晰。
- Issue 和 PR 有持续响应。
- 版本发布透明。
- 有可持续的维护计划。

**项目原则：不要为了追求 GitHub Star 而开发 QuietOffice，要为了让用户愿意长期使用而开发 QuietOffice。**

Star 是结果，用户信任才是产品价值。

---

## 附录：建议的首轮实施顺序

1. 创建 GitHub Public 仓库，添加 Apache 2.0 标准许可证文本。
2. 建立 README、CONTRIBUTING、SECURITY，以及最小产品原则与路线图。
3. 建立 C++20 + Qt 6.12 LTS + CMake 工程，配置 Windows CI 与 Qt Test 最小用例。
4. 冻结依赖版本，实现 `qo_core` / `qo_ooxml` / `qo_writer_core` target 边界。
5. 执行 P1 POC：ZIP Package、字节偏移扫描、`w:p` / `w:tbl` 块保留、替换一个段落、SHA-256 验证、Word/WPS 复核。
6. POC 通过后进入 Writer 内部 Alpha：能力检测、可编辑段落与单级列表、只读表格/图片、保存与恢复。
7. 补齐 Linux/Clang Fuzz、安全阈值、30 份真实 DOCX 回归与安装包。
8. 发布 QuietOffice 0.1.0 Preview，明确标注为有限编辑预览版。
9. 进行 6–8 周市场验证（Go/No-Go）。
10. 根据验证结果决定是否进入 Writer 0.2、Sheets 与 Slides 阶段。

> 本文是项目规划文件，不构成法律意见，也不代表所有技术选型和兼容性目标已经实现。许可证、依赖许可、平台支持和文件兼容性应在实际开发及发布前逐项验证。
