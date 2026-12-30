# QuietOffice 开源项目规划书

**版本：** v1.0  
**状态：** 项目规划稿  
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
    ADR-0002-document-model.md
    ADR-0003-ooxml-preservation.md
    ADR-0004-network-policy.md
    ADR-0005-license-policy.md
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
│   │   └── code-quality.yml
│   ├── CODEOWNERS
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

### 7.1 技术栈

| 领域 | 规划选择 |
|---|---|
| 编程语言 | C++20 |
| 桌面框架 | Qt 6（优先选择适合项目的受支持版本） |
| UI | Qt Widgets |
| 构建系统 | CMake |
| 文档格式 | OOXML |
| ZIP | 经许可证审查的 ZIP 库 |
| XML | Qt XML 能力或经审查的解析库 |
| 测试 | Qt Test 或适用的 C++ 测试框架 |
| 首发平台 | Windows x64 |

具体 Qt 版本、模块和第三方库应在工程初始化时根据兼容性、维护状态和许可证重新确认。

### 7.2 分层架构

```text
Application Layer
    MainWindow
    TabManager
    DocumentFactory

Document Engines
    Writer
    Sheets
    Slides

Shared Core
    Document
    FileStore
    Recovery
    Error Handling
    Settings

OOXML Infrastructure
    ZIP Package
    XML
    Relationships
    Package Preservation

Platform Layer
    Qt Core
    Qt Gui
    Qt Widgets
    Operating System
```

### 7.3 架构原则

1. 采用模块化单体，不急于拆分微服务或插件系统。
2. Word、Sheets、Slides 使用各自独立的文档模型。
3. 文档引擎不依赖 Qt Widgets。
4. 表格核心尽量只依赖 Qt Core。
5. UI 不作为文档数据的唯一来源。
6. 公共模块只承载真正通用的能力。
7. 避免过早引入数据库、复杂线程体系和不必要的抽象。

### 7.4 文档模型建议

**Writer**
- 使用独立文档模型表达项目实际支持的文档结构。
- 可使用 QTextDocument 作为早期编辑或显示适配层。
- 不把 QTextDocument 直接视为完整 Word 文档模型。
- 通过 DocxCodec 和原始 OOXML Package 处理文件读写及保留。

**Sheets**
- 使用 QTableView 和独立数据模型。
- 公式引擎独立实现并独立测试。
- 逐步支持 tokenizer、parser、AST、evaluator 和依赖关系管理。

**Slides**
- 使用独立幻灯片模型。
- 初期可通过 QPainter 实现基础渲染。
- 先实现文本框、形状、图片和基础布局。

### 7.5 OOXML 文件安全与保留策略

核心方向是：以原始 OOXML 包为基准，只更新确实需要修改的部件。

- 未修改的部件尽可能逐字节保留。
- 修改部件时谨慎维护其关系和引用。
- 未知特性不能静默丢弃。
- 第一阶段优先实现部件级保留，再逐步探索节点级保留。
- 对不支持或无法安全处理的内容，应提供明确提示、只读处理或谨慎编辑策略。

需要通过真实文件和回归测试验证，而不是仅凭设计承诺兼容性。

### 7.6 文件保存与恢复

建议实现：
- 原子保存。
- 保存前备份（如 `.bak`）。
- 崩溃恢复快照。
- 文件完整性检查。
- 保存失败时保留原文件。
- 明确提示无法保留或无法解析的内容。

---

## 8. 开发路线与版本计划

### 8.1 阶段规划

| 阶段 | 主要任务 | 交付目标 |
|---|---|---|
| P0 | 项目初始化 | GitHub 仓库、CMake、CI |
| P1 | 基础设施 | OOXML、文件保存、恢复 |
| P2 | Writer | DOCX 基础编辑 |
| P3 | Writer 完善 | 排版、图片、表格、PDF |
| P4 | Sheets | XLSX、公式、工作表 |
| P5 | Slides | PPTX、画布、放映 |
| P6 | 稳定化 | 兼容性、性能、安全 |
| P7 | 正式发布 | QuietOffice 1.0 |

### 8.2 首个公开里程碑：QuietOffice 0.1.0

定位：Writer Preview。

交付条件建议：
- 能够安装和启动。
- 能够创建和打开基础 DOCX。
- 支持基本文字编辑和格式。
- 可以保存并重新打开。
- 能导出基础 PDF（若实现条件成熟）。
- 输出文件可被目标办公软件打开。
- 具备基本崩溃恢复能力。
- 不包含广告、账号、会员和遥测。

0.1.0 应明确标注为预览版，不应宣传为成熟办公套件。

### 8.3 发布策略

- P0 完成后即可公开仓库。
- P2 完成后发布第一个可供用户试用的版本。
- 不必等三个模块全部完成才公开开发。
- 每个里程碑以可构建、可测试、可验证的成果为准。
- 不为追赶版本号而牺牲文件安全和质量。

---

## 9. CI、测试与质量保证

### 9.1 GitHub Actions 工作流

| 工作流 | 触发条件 | 任务 |
|---|---|---|
| Windows Build | PR、Push | 编译程序 |
| Unit Tests | PR、Push | 单元测试 |
| Integration Tests | PR、Push | 集成测试 |
| Code Quality | PR | 格式和静态检查 |
| Release Build | Tag | 正式构建 |
| Dependency Review | 依赖变化 | 依赖审查 |

第一版优先支持 Windows x64。待产品稳定后再扩展 Linux 和 macOS。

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
│   └── unknown_features/
├── xlsx/
│   ├── basic/
│   ├── formulas/
│   ├── styles/
│   └── multiple_sheets/
└── pptx/
    ├── basic/
    ├── shapes/
    ├── images/
    └── layouts/
```

测试样本应由项目自行创建，或确认具有合法使用和分发权。不得未经授权将用户私人文档放入公开仓库。

### 9.3 核心测试类别

| 测试类型 | 目标 |
|---|---|
| Unit Test | 类、函数和算法正确性 |
| Round-trip Test | 打开、保存、重开后的内容正确性 |
| Compatibility Test | 与 WPS、Microsoft Office、LibreOffice 的互操作 |
| Fault Injection | 保存失败、进程崩溃、文件损坏等情况 |
| Unknown Part Preservation | 未知 OOXML 部件的保留能力 |

**Unknown Part Preservation Test** 是项目重要测试：打开含未知部件的文档，修改一个已支持的内容并保存，再验证未知部件及其相关关系是否得到正确保留。

### 9.4 发布产物

正式 Release 建议包含：
- 可执行安装包。
- ZIP 便携包（如提供）。
- SHA-256 校验值。
- 版本说明。
- 第三方许可证清单。
- 对应源码 Tag。

---

## 10. 品牌与官方渠道

### 10.1 品牌建议

| 项目 | 方案 |
|---|---|
| 名称 | QuietOffice |
| 简称 | QO |
| 英文口号 | Quiet Office. Open Freedom. |
| 中文口号 | 安静办公，自由使用 |
| 主色 | 深蓝灰 |
| 辅助色 | 柔和绿色 |
| 界面 | 白色、浅灰、克制 |
| Logo | 简洁几何图形 |

Logo 不应直接仿用 Word、Excel、PowerPoint 的视觉标识，以避免品牌混淆。

### 10.2 官方渠道

| 渠道 | 用途 |
|---|---|
| GitHub | 代码、Issue、PR、Release |
| GitHub Discussions | 社区交流 |
| 官方网站 | 下载、介绍、文档 |
| Gitee | 国内代码镜像，后续建立 |
| 社区论坛 | 用户交流，视发展情况建设 |

官方网站初期只需包含 Home、Features、Download、Documentation、Roadmap、Contribute、Privacy 等页面。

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
| `CODE_OF_CONDUCT.md` | 必须 |
| `docs/product/principles.md` | 必须 |
| `docs/architecture/overview.md` | 必须 |
| `docs/roadmap.md` | 必须 |
| `THIRD_PARTY_LICENSES.md` | 必须 |
| `CHANGELOG.md` | 建议 |
| `.github/FUNDING.yml` | 后续 |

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

### 第 1 周：开源项目初始化
- 创建 GitHub 仓库。
- 设置 Apache 2.0。
- 建立 README、LICENSE、CONTRIBUTING。
- 建立项目目录。
- 建立产品原则和技术路线文档。
- 建立 CMake 工程。

### 第 2 周：工程基础建设
- 配置 Qt 和 C++20。
- 建立模块化构建系统。
- 建立 CI 自动构建。
- 建立单元测试框架。
- 建立主窗口和空白页签。

### 第 3 周：文件安全底座
- 实现 ZIP Package。
- 实现 OOXML 部件读取。
- 实现原始部件保留。
- 实现 QSaveFile 原子保存。
- 编写未知部件保留测试。

### 第 4 周：Writer 最小闭环
- 打开 DOCX。
- 解析段落和文字。
- 映射至 QTextDocument。
- 修改文字。
- 保存 DOCX。
- 重新打开并验证。

30 天是启动节奏，不是功能完成时间承诺。文件格式处理应以真实测试结果为准。

---

## 14. 风险与应对

| 风险 | 可能后果 | 应对策略 |
|---|---|---|
| OOXML 兼容不足 | 文档内容或格式变化 | 限定支持范围、真实样本回归 |
| 未知内容丢失 | 用户文件受损 | 原始部件保留、明确提示、回归测试 |
| Word 分页复杂 | 显示与 Office 不一致 | 分阶段实现，不承诺完整兼容 |
| PPT 排版复杂 | 幻灯片布局偏差 | 先支持常用子集 |
| 公式引擎复杂 | 计算结果错误 | 独立测试、逐步扩展函数 |
| 范围膨胀 | 项目长期无法交付 | 严格控制 MVP |
| 维护资源不足 | 修复和发布停滞 | 优先 Writer、逐步建立维护者 |
| 许可证不合规 | 分发和法律风险 | 依赖清单、许可证审查、发布检查 |

---

## 15. 最终项目决策总表

| 类别 | 决策 |
|---|---|
| 项目名称 | QuietOffice |
| 项目类型 | 开源桌面办公套件 |
| 治理模式 | Owner 主导，社区贡献 |
| 代码托管 | GitHub |
| 国内镜像 | Gitee，后续同步 |
| 许可证倾向 | Apache 2.0 |
| 贡献者规范 | 初期采用 DCO |
| 开发语言 | C++20 |
| 桌面框架 | Qt 6 |
| 构建系统 | CMake |
| UI | Qt Widgets |
| 架构 | 模块化单体 |
| 文件格式 | OOXML |
| 首发平台 | Windows x64 |
| 首发模块 | Writer |
| 第二模块 | Sheets |
| 第三模块 | Slides |
| 联网策略 | 默认离线 |
| 广告 | 不加入 |
| 强制会员 | 不加入 |
| 遥测 | 不加入 |
| AI | 不捆绑 |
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

1. 创建 GitHub Public 仓库。
2. 添加 Apache 2.0 标准许可证文本。
3. 建立 README、CONTRIBUTING、SECURITY、CODE_OF_CONDUCT。
4. 建立 `docs/product/principles.md` 和 `docs/roadmap.md`。
5. 建立 C++20 + Qt 6 + CMake 工程。
6. 配置 Windows CI。
7. 建立 OOXML Package 读取与保留测试。
8. 完成 Writer 的 DOCX 最小编辑闭环。
9. 发布 0.1.0 Preview。
10. 根据真实用户反馈决定后续功能优先级。

> 本文是项目规划文件，不构成法律意见，也不代表所有技术选型和兼容性目标已经实现。许可证、依赖许可、平台支持和文件兼容性应在实际开发及发布前逐项验证。
