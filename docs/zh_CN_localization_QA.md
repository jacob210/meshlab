# MeshLab zh_CN Localization QA

## Current Status

- Translation source: `resources/translations/meshlab_zh_CN.ts`
- Current lupdate result: 977 source texts, 0 new texts.
- Current lrelease result: 712 generated translations, 712 finished, 0 unfinished, 265 untranslated source texts ignored.
- Build QM path: `build-local/src/meshlab_zh_CN.qm`
- App bundle QM path: `build-local/src/distrib/meshlab.app/Contents/Resources/translations/meshlab_zh_CN.qm`
- Install QM path: `/private/tmp/meshlab-install/meshlab.app/Contents/Resources/translations/meshlab_zh_CN.qm`
- Stage 5 package verification scripts:
  - `scripts/common/copy_translations.sh`
  - `scripts/common/verify_translations.sh`
- Runtime language switches verified with `MESHLAB_LANG=zh_CN`, `MESHLAB_LANG=en_US`, and `MESHLAB_LANG=C`.

## GUI Verification

- `MESHLAB_LANG=zh_CN open -n build-local/src/distrib/meshlab.app` launched the real macOS GUI successfully.
- The main window showed Chinese menu items: `文件`, `编辑`, `过滤器`, `渲染`, `视图`, `帮助`.
- The main toolbar showed Chinese actions including `新建空工程`, `打开项目(O)`, `导入网格(I)`, `重新加载(R)`, `全部重新加载(R)`, `导出网格(E)`, `保存快照(T)`, `显示图层对话框`, and `未编辑`.
- `MESHLAB_LANG=en_US` launched the GUI with English menu items and toolbar labels.
- `MESHLAB_LANG=C` launched the GUI with English menu items and toolbar labels.
- `QT_QPA_PLATFORM=offscreen .../meshlab --version` returned `MeshLab 2025.07` for `zh_CN`, `en_US`, and `C`.
- No startup crash was observed in the verified language modes.
- The macOS application menu showed `关于 MeshLab` and `首选项...`.
- The File menu showed translated actions including `新建空工程...`, `打开项目...`, `项目另存为...`, `导入网格...`, `导出网格...`, `网格导出为...`, `重新加载`, `全部重新加载`, and `保存快照`.
- The Help menu showed translated actions including `插件信息`, `在线文档`, `屏幕快速帮助`, `提交 Bug`, and `检查更新`.
- The Filter menu showed translated categories including `选择`, `清理与修复`, `创建新网格图层`, `重网格化、简化与重建`, `质量测量与计算`, `法线、曲率与方向`, `点集`, `采样`, `纹理`, `相机`, and `其他`.
- `Plugin Information` was opened through `帮助 -> 插件信息`; title, buttons, and the empty-list message were Chinese. The current mini app reported `未加载任何插件。`, so plugin list content and plugin IDs still need a full bundle QA pass.
- `Save Snapshot` was opened from the toolbar; title, labels, background options, tooltips, and Save/Cancel buttons were Chinese, with no visible layout clipping.
- `About MeshLab` was opened from the macOS app menu; title and OK button were Chinese, while copyright, authors, institutions, URLs, and long HTML informational text remained original/English. No mojibake or obvious clipping was observed.
- `Layer Dialog` toolbar toggle was translated and could be enabled, but the empty project did not expose a populated layer list for deeper QA.
- `Save Mesh Attributes`, `Filter Dock`, and high-frequency filter parameter panels could not be fully inspected in `build-local` because this mini app did not load plugins or import/export handlers. They should be checked with a full packaged app that includes IO and filter plugins.
- No file extension or file filter corruption was observed in TS inspection; wildcard strings such as `*.xml`, `*.ply`, and `*.obj` remain preserved when present.

## Package Content Verification

- `scripts/common/verify_translations.sh build-local/src/distrib/meshlab.app` passed.
- Verified local app bundle files:
  - `build-local/src/distrib/meshlab.app/Contents/Resources/translations/meshlab_zh_CN.qm`
  - `build-local/src/distrib/meshlab.app/Contents/Resources/translations/qtbase_zh_CN.qm`
- `scripts/common/copy_translations.sh /private/tmp/meshlab-install/meshlab.app/Contents/Resources/translations /private/tmp/meshlab-install` passed.
- `scripts/common/verify_translations.sh /private/tmp/meshlab-install/meshlab.app` passed.
- Verified install-tree app bundle files:
  - `/private/tmp/meshlab-install/meshlab.app/Contents/Resources/translations/meshlab_zh_CN.qm`
  - `/private/tmp/meshlab-install/meshlab.app/Contents/Resources/translations/qtbase_zh_CN.qm`
- `MESHLAB_LANG=zh_CN build-local/src/distrib/meshlab.app/Contents/MacOS/meshlab --version` returned `MeshLab 2025.07`.
- `MESHLAB_LANG=en_US build-local/src/distrib/meshlab.app/Contents/MacOS/meshlab --version` returned `MeshLab 2025.07`.
- `MESHLAB_LANG=C build-local/src/distrib/meshlab.app/Contents/MacOS/meshlab --version` returned `MeshLab 2025.07`.

## Qt Translation Files

- Stage 5 found `qtbase_zh_CN.qm` at `/opt/homebrew/opt/qt@5/translations/qtbase_zh_CN.qm`.
- The common copy script copies `qtbase_zh_CN.qm` when available.
- Missing `qtbase_zh_CN.qm` is treated as a warning, not a deploy failure.
- Missing `meshlab_zh_CN.qm` is treated as a deploy failure.
- With `qtbase_zh_CN.qm` copied, Qt standard dialogs/buttons have the expected translation file available in the app bundle. UI-level standard dialog verification still needs a full packaged app pass.

## Build Verification

- A full non-mini configure attempt in `build-full-check` reached plugin configuration including `meshlabplugins/edit_align`, but CMake generation failed in unrelated `libE57Format` install export handling: target `E57Format` required `external-xerces` not in an export set.
- A targeted non-mini build was configured in `build-full-check-edit-align-opt` with `MESHLAB_PLUGINS=meshlabplugins/edit_align` and `CMAKE_SKIP_INSTALL_RULES=ON`.
- The targeted build compiled `AlignPairWidget.cpp` and `edit_align.cpp` and linked `build-full-check-edit-align-opt/src/distrib/plugins/libedit_align.so`.
- Observed warnings were existing deprecation warnings in Qt/trackball/align dialog code, not errors from the localization fix.

## lupdate Warnings

- Previous Qt5 lupdate warnings in `src/meshlabplugins/edit_align` have been fixed.
- Root cause: lupdate mistook `MeshNode::tr()` transform accessors for translation calls.
- Fix: replaced direct `.tr()` calls in the affected plugin files with a local `alignNodeTransform()` helper that calls the same accessor through a member-function pointer.
- Current lupdate output has no `Cannot invoke tr() like this` warnings.
- The `edit_align` fix has now been compile-checked in the targeted non-mini build described above.

## Added Translation Coverage

- Core app remains covered for main menu and toolbar actions.
- Additional coverage was added for align/reference/pick-points dialogs.
- Additional coverage was added for high-frequency plugins and filters:
  - `SelectionFilterPlugin`
  - `ExtraMeshFilterPlugin`
  - `TriOptimizePlugin`
  - `FilterDocSampling`
  - `FilterCreate`
  - `FilterGeodesic`
  - `FilterIcpPlugin`
  - `FilterUnsharp`
  - `QualityMapperPlugin`
  - edit/decorate plugin descriptions

## Risk Terms Kept In English

These are intentionally not translated:

- Filter/internal IDs: `set_selection_all`, `set_selection_none`, `meshing_remove_selected_vertices`, `meshing_surface_subdivision_loop`, `compute_matrix_from_translation`, `apply_matrix_inverse`.
- File format tokens: `PLY`, `STL`, `OBJ`, `QOBJ`, `OFF`, `FBX`, `JSON`, `GLTF`, `GLB`, `WRL`.
- Axis/channel/OpenGL tokens: `R`, `G`, `B`, `X`, `Y`, `Z`, `x`, `y`, `RGB`, `RGBA`, `FBO`, `FP32`, `ICP`.
- File extensions and filters: `.mlx`, `.xml`, `.ply`, `.obj`, `.qmap`, `*.xml`, `*.mlx`, `*.ply`, `*.obj`.
- Paths, URLs, shader names, API keys, XML/MLX keys, script serialization names, plugin IDs, PyMeshLab filter names, and Rich parameter first key arguments.

## Extracted But Risky Contexts

Future translation work should be conservative in these contexts:

- `BaseMeshIOPlugin`: mostly file format tokens.
- `ExtraMeshFilterPlugin`: contains both user-visible filter names/descriptions and machine-readable filter IDs.
- `SelectionFilterPlugin`: contains both user-visible names/descriptions and machine-readable filter IDs.
- `QualityMapperDialogClass`: contains channel labels and numeric tokens.
- `QObject`: contains file filter fragments.
- `BaseMeshIOPlugin`, `JSONIOPlugin`, `IOglTFPlugin`, `IoX3DPlugin`, `TriIOPlugin`, `TxtIOPlugin`, `U3DIOPlugin`: mostly format identifiers.

## Packaging Checklist

- Confirmed `meshlab_zh_CN.qm` is generated during normal builds.
- Confirmed `cmake --install build-local --component Translations` installs `meshlab_zh_CN.qm`.
- Confirmed macOS app bundle contains `Contents/Resources/translations/meshlab_zh_CN.qm`.
- Confirmed macOS app bundle can include `Contents/Resources/translations/qtbase_zh_CN.qm`.
- Added deploy script hooks so Windows portable/package should contain `translations/meshlab_zh_CN.qm` next to the app root.
- Added deploy script hooks so Linux AppDir/package should contain `usr/share/meshlab/translations/meshlab_zh_CN.qm`.
- Linux tar.gz archives are created from portable artifact roots. Stage 6 adds this as a verification-only step in `BuildMeshLabZhCN.yml`; local execution still has to wait for GitHub Actions.
- Added verification before signing, notarization, DMG, NSIS installer, deb setup, portable cleanup completion, and AppImage creation.
- Run manual GUI QA on plugin-loaded dialogs and filter menus before publishing localized builds.
- Confirm `qtbase_zh_CN.qm` availability in each CI/build Qt installation.
- The project can move to the next stage for manually triggering the zh_CN workflow, downloading artifacts, and running full package GUI QA. Formal release package generation should wait until platform artifacts are inspected and a full plugin bundle receives visual QA.

## Stage 6 CI Integration

- Stage 6 added `.github/workflows/BuildMeshLabZhCN.yml` for unsigned zh_CN artifact verification.
- Stage 6 modified `.github/actions/2_deploy/action.yml` with a `sign-and-notarize` input. Existing workflows keep the default `true`; the zh_CN workflow passes `false`.
- The workflow is manual-only through `workflow_dispatch` and does not run on push or pull request.
- The matrix follows official runner labels:
  - `ubuntu-22.04`
  - `ubuntu-22.04-arm`
  - `macos-15-intel`
  - `macos-latest`
  - `windows-latest`
- The precision input supports `single_precision`, `double_precision`, or `both`.
- Artifact names include `MeshLab`, `zh_CN`, `unsigned`, platform, architecture, and precision.
- Translation verification before upload:
  - macOS verifies the staged `.app`.
  - Windows verifies the portable `install/` root.
  - Linux verifies the AppDir/root under `install/`.
- Linux tar.gz is generated by the zh_CN workflow from the portable root and checked with `tar -tf`.
- Linux deb content is checked with `dpkg-deb -c` when a `.deb` exists; otherwise the workflow warns and relies on AppDir/root verification.
- `meshlab_zh_CN.qm` is required. `qtbase_zh_CN.qm` is optional and produces a warning if missing.
- No signing secrets, notarization credentials, Release action, tags, or release assets are used by the zh_CN workflow.
- This local stage only performed YAML/static validation; actual multi-platform results must come from GitHub Actions.
- Run GitHub Actions builds for macOS, Windows, and Linux through the new manual workflow.
- Keep artifact names explicit, for example with `zh_CN` and `unsigned` when appropriate.
- Run `scripts/common/verify_translations.sh` on each platform artifact root before upload.
- Inspect final artifacts, not only install trees:
  - macOS `.app` inside DMG or package staging.
  - Windows portable root and NSIS installer input.
  - Linux AppDir, AppImage, tar.gz, and deb contents.
- Do not create a GitHub Release until artifact content and full plugin GUI QA pass.
