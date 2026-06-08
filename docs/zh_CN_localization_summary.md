# MeshLab zh_CN Localization Summary

## 工作目标

基于 MeshLab 官方开源项目制作简体中文汉化版，并完成 macOS arm64 ad-hoc signed 测试包。

## 主要成果

* 新增 Qt Linguist 翻译文件：
  * `resources/translations/meshlab_zh_CN.ts`
* CMake 支持生成：
  * `meshlab_zh_CN.qm`
* `main.cpp` 支持：
  * `MESHLAB_LANG=zh_CN`
  * `MESHLAB_LANG=en_US`
  * `MESHLAB_LANG=C`
* zh_CN 发行包默认中文启动；
* 保留英文回退能力；
* macOS app bundle 包含：
  * `meshlab_zh_CN.qm`
  * `qtbase_zh_CN.qm`
* 新增通用脚本：
  * `scripts/common/copy_translations.sh`
  * `scripts/common/verify_translations.sh`
* macOS / Windows / Linux deploy 脚本接入 translations 复制和验证；
* 新增 zh_CN unsigned artifact workflow：
  * `.github/workflows/BuildMeshLabZhCN.yml`
* 完成 macOS arm64 ad-hoc signed 测试包；
* 已完成菜单栏深度汉化：
  * 编辑菜单；
  * 过滤器菜单孙选项；
  * 渲染菜单部分选项。

## 验证结果

* `lupdate` completed without warnings.
* `lrelease` succeeded and generated `meshlab_zh_CN.qm`.
* Latest local `lrelease` result:
  * `生成 1014 条翻译（1014 条已经完成和 0 条未完成）`
  * `忽略 264 条未翻译源文本`
* macOS app bundle translations verification passed:
  * `meshlab_zh_CN.qm` found.
  * `qtbase_zh_CN.qm` found.
* macOS arm64 architecture check passed for the local test app.
* ad-hoc codesign verification passed for the local test app:
  * `codesign --verify --deep --strict --verbose=4`
* Runtime language checks passed locally:
  * `MESHLAB_LANG=zh_CN`
  * `MESHLAB_LANG=en_US`
  * `MESHLAB_LANG=C`
* GUI verification passed locally:
  * Double-click launch defaults to Chinese for the zh_CN app.
  * `MESHLAB_LANG=en_US` falls back to English.

## 风险与限制

* 当前不是 Developer ID signed；
* 当前没有 notarization；
* macOS 用户可能需要右键打开或在隐私与安全性中允许打开；
* full plugin GUI QA 仍需进一步人工检查；
* Windows/Linux 包尚需 GitHub Actions artifact 验证；
* 不处理 LibE57 等非本地化问题。

## 翻译安全原则

* 不翻译 PyMeshLab filter name；
* 不翻译内部 ID；
* 不翻译脚本/API key；
* 不翻译 Rich 参数 key；
* 不翻译 shader 文件名和 `.gdp` 资源名；
* 不翻译文件扩展名和通配符。
