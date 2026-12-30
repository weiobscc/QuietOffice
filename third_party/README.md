# Third-party dependencies

本目录用于记录第三方依赖说明；POC 阶段不在此直接复制第三方源码。

- **minizip-ng 4.2.2**（zlib License）：构建时由 `FetchContent` 拉取，用于 OOXML ZIP 包读写。
- **zlib-ng**：由 minizip-ng 的 `MZ_FETCH_LIBS=ON` 在构建时传递拉取。
- **Qt 6**（LGPLv3 / 商业许可）：本机验证使用 Qt 6.5.3 动态链接；正式分发前需按规划 v1.1 的 ADR-0005 完成许可证合规清单。

正式发布前应由 `THIRD_PARTY_LICENSES.md` 汇总依赖名称、版本、许可证、来源与分发方式。
