# zh_CN Packaging Plan

## Current Localization Build State

- TS file: `resources/translations/meshlab_zh_CN.ts`
- Generated QM in local build: `build-local/src/meshlab_zh_CN.qm`
- Copied QM in macOS app bundle: `build-local/src/distrib/meshlab.app/Contents/Resources/translations/meshlab_zh_CN.qm`
- Installed QM: `/private/tmp/meshlab-install/meshlab.app/Contents/Resources/translations/meshlab_zh_CN.qm`
- Qt standard zh_CN translation found on this macOS host: `/opt/homebrew/opt/qt@5/translations/qtbase_zh_CN.qm`
- Verified macOS bundle translation files:
  - `build-local/src/distrib/meshlab.app/Contents/Resources/translations/meshlab_zh_CN.qm`
  - `build-local/src/distrib/meshlab.app/Contents/Resources/translations/qtbase_zh_CN.qm`
  - `/private/tmp/meshlab-install/meshlab.app/Contents/Resources/translations/meshlab_zh_CN.qm`
  - `/private/tmp/meshlab-install/meshlab.app/Contents/Resources/translations/qtbase_zh_CN.qm`
- Current lrelease result: 712 generated translations, 712 finished, 0 unfinished, 265 untranslated source texts ignored.
- Current lupdate result: 977 source texts and no `Cannot invoke tr() like this` warnings.
- Runtime loading supports `MESHLAB_LANG=zh_CN`, `MESHLAB_LANG=en_US`, and `MESHLAB_LANG=C`.
- `edit_align` targeted non-mini compile check passed in `build-full-check-edit-align-opt`; `AlignPairWidget.cpp` and `edit_align.cpp` compiled and `libedit_align.so` linked.
- GUI QA has verified the macOS main window, main menus, toolbar, About dialog, Plugin Info dialog, Save Snapshot dialog, and English fallback modes. Plugin-loaded filter panels still need full bundle QA.

## Translation File Targets

### macOS

- MeshLab translation target:
  - `meshlab.app/Contents/Resources/translations/meshlab_zh_CN.qm`
- Qt standard translation target when available:
  - `meshlab.app/Contents/Resources/translations/qtbase_zh_CN.qm`
- `scripts/macOS/internal/2a_appbundle.sh` now calls `scripts/common/copy_translations.sh` after `macdeployqt` and before removing non-bundle install-root content.
- `scripts/macOS/internal/2a_appbundle.sh` now verifies the app bundle with `scripts/common/verify_translations.sh`.
- `scripts/macOS/internal/2d_dmg.sh` verifies translations before renaming the app bundle and running `appdmg`.
- This places translation verification before codesign, notarization, and DMG generation.

### Windows

- MeshLab translation target:
  - `translations/meshlab_zh_CN.qm`
- Qt standard translation target:
  - `translations/qtbase_zh_CN.qm`
- `scripts/Windows/internal/2a_portable.sh` now calls `scripts/common/copy_translations.sh` after `windeployqt`.
- `scripts/Windows/internal/2a_portable.sh` now verifies the portable root with `scripts/common/verify_translations.sh`.
- `scripts/Windows/internal/2c_installer.sh` verifies the installer input directory before running NSIS.
- `resources/windows/meshlab.nsi` recursively installs the whole distribution folder with `File /nonfatal /a /r "${DISTRIB_FOLDER}\"`, so NSIS should include translations if the portable distribution already contains them.

### Linux

- MeshLab translation target:
  - `usr/share/meshlab/translations/meshlab_zh_CN.qm`
- Qt standard translation target:
  - `usr/share/meshlab/translations/qtbase_zh_CN.qm`, or another path covered by runtime search.
- The CMake install component currently installs MeshLab translations to `share/meshlab/translations` in Unix layout.
- `scripts/Linux/internal/2a_make_bundle.sh` now copies and verifies translations in `usr/share/meshlab/translations`.
- `scripts/Linux/internal/2b_deb.sh` verifies translations before deb packaging setup.
- `scripts/Linux/internal/2c_portable.sh` verifies translations after `linuxdeploy` and library cleanup. The cleanup only targets `usr/lib/meshlab`, not `usr/share/meshlab/translations`.
- `scripts/Linux/internal/2d_appimage.sh` verifies translations before invoking `linuxdeploy --output appimage`.
- Linux static checks confirm the deploy flow should preserve `usr/share/meshlab/translations` through AppDir, portable, deb setup, and AppImage packaging.
- In the official release flow, Linux tar.gz archives are created in `.github/workflows/CreateRelease.yml` from the portable artifact roots. Stage 6 adds equivalent verification-only tar.gz creation in `BuildMeshLabZhCN.yml` without creating a Release.

## Stage 5 Script Changes

- `scripts/common/copy_translations.sh`
  - Copies required `meshlab_zh_CN.qm` into a target translations directory.
  - Searches current target, install roots, app bundles, Unix share paths, and local build outputs for the MeshLab QM.
  - Attempts to copy `qtbase_zh_CN.qm` from `QTDIR`, `QT_DIR`, `Qt5_DIR`, Homebrew Qt, Linux Qt, and common Windows Qt layouts.
  - Fails if `meshlab_zh_CN.qm` is missing.
  - Warns but does not fail if `qtbase_zh_CN.qm` is missing.
- `scripts/common/verify_translations.sh`
  - Accepts a package root or `.app` bundle.
  - Verifies macOS, Windows portable, and Linux AppDir translation layouts.
  - Fails if `meshlab_zh_CN.qm` is missing.
  - Warns but does not fail if `qtbase_zh_CN.qm` is missing.
- `scripts/macOS/internal/2a_appbundle.sh`
  - Copies and verifies translations after `macdeployqt`.
- `scripts/macOS/2_deploy.sh`
  - Runs the translation copy step through `2a_appbundle.sh`.
- `scripts/macOS/internal/2d_dmg.sh`
  - Verifies translations before DMG creation.
- `scripts/Windows/internal/2a_portable.sh`
  - Copies and verifies `translations/meshlab_zh_CN.qm`.
  - Copies `translations/qtbase_zh_CN.qm` when available.
- `scripts/Windows/internal/2c_installer.sh`
  - Verifies installer input already contains translations.
- `resources/windows/meshlab.nsi`
  - Recursive install should include translations if they exist in `DISTRIB_FOLDER`.
  - No explicit NSIS file listing is required unless future scripts stop using recursive copy.
- `scripts/Linux/internal/2a_make_bundle.sh`
  - Copies and verifies `usr/share/meshlab/translations/meshlab_zh_CN.qm`.
  - Copies `qtbase_zh_CN.qm` when available.
- `scripts/Linux/internal/2b_deb.sh`
  - Verifies translations before deb packaging setup.
- `scripts/Linux/internal/2c_portable.sh`
  - Verifies translations after linuxdeploy cleanup.
- `scripts/Linux/internal/2d_appimage.sh`
  - Verifies translations before AppImage creation.
- `.github/actions/2_deploy/action.yml`
  - No immediate logic change required, but the deploy action should call updated platform scripts.
- `.github/workflows/BuildMeshLab.yml`
  - Existing artifact upload from `install/` and `packages/MeshLab*` should include translations once deploy scripts copy them.
- `.github/workflows/CreateRelease.yml`
  - Existing artifact packaging should include translations once platform artifacts contain them.

## Qt Translation Strategy

- `meshlab_zh_CN.qm` is required and missing it fails deploy verification.
- `qtbase_zh_CN.qm` is optional:
  - If found, it is copied next to `meshlab_zh_CN.qm`.
  - If absent, deploy prints a warning and continues.
  - This keeps MeshLab's own zh_CN package usable even when a Qt distribution omits Qt standard translations.
- On this macOS host, `qtbase_zh_CN.qm` was found and copied from `/opt/homebrew/opt/qt@5/translations/qtbase_zh_CN.qm`.

## Next CI And Package Verification

- Stage 6 added `.github/workflows/BuildMeshLabZhCN.yml` for manual unsigned zh_CN artifact verification.
- Stage 6 also added a `sign-and-notarize` input to `.github/actions/2_deploy/action.yml`; the default remains `true` for existing workflows, while the zh_CN workflow passes `false`.
- Existing official workflow notes:
  - `BuildMeshLab.yml` builds on `ubuntu-22.04`, `ubuntu-22.04-arm`, `macos-15-intel`, `macos-latest`, and `windows-latest`.
  - Official builds use `single_precision` and `double_precision`.
  - Official portable artifacts use `install/`.
  - Official package artifacts use `packages/MeshLab*`.
  - Linux tar.gz archives are created in `CreateRelease.yml` from downloaded portable artifact roots.
  - The deploy action calls `scripts/${runner.os}/2_deploy.sh`, so it reaches the platform deploy scripts updated in Stage 5.
- `BuildMeshLabZhCN.yml` uses `workflow_dispatch` only. It has no `push` or `pull_request` trigger.
- Inputs:
  - `version`, default `zh_CN-dev`, used only in artifact names after filename-safe sanitization.
  - `precision`, one of `single_precision`, `double_precision`, or `both`.
  - `upload_artifacts`, default `true`.
  - `run_package_checks`, default `true`.
- Matrix coverage:
  - macOS Intel: `macos-15-intel`.
  - macOS Apple Silicon: `macos-latest`.
  - Windows x86_64: `windows-latest`.
  - Linux x86_64: `ubuntu-22.04`.
  - Linux aarch64: `ubuntu-22.04-arm`.
- Artifact naming uses:
  - `MeshLab_<version>_zh_CN_unsigned_<platform>_<arch>_<precision>_precision_portable`
  - `MeshLab_<version>_zh_CN_unsigned_<platform>_<arch>_<precision>_precision_packages`
  - Linux additionally uploads `MeshLab_<version>_zh_CN_unsigned_<platform>_<arch>_<precision>_precision_portable_tar_gz`.
- Package-content checks before upload:
  - macOS: locate an `.app` under `install/`, run `scripts/common/verify_translations.sh`, and list `Contents/Resources/translations`.
  - Windows: run `scripts/common/verify_translations.sh install`, require `install/translations/meshlab_zh_CN.qm`, and list the portable translations directory.
  - Linux: run `scripts/common/verify_translations.sh install`, require `install/usr/share/meshlab/translations/meshlab_zh_CN.qm`, and list the AppDir/root translations directory.
- Linux tar.gz handling:
  - The zh_CN workflow creates `packages/<artifact_base>_portable.tar.gz` directly from `install/`.
  - It verifies the archive with `tar -tf`.
  - `meshlab_zh_CN.qm` inside `usr/share/meshlab/translations` is required.
  - `qtbase_zh_CN.qm` is reported when present and warned when missing.
- Linux deb handling:
  - If a `.deb` exists in `packages/`, the workflow inspects it with `dpkg-deb -c`.
  - If no `.deb` exists, the workflow warns and relies on AppDir/root verification.
- Qt translation CI policy:
  - Missing `meshlab_zh_CN.qm` fails verification.
  - Missing `qtbase_zh_CN.qm` prints a warning and does not fail.
- The zh_CN workflow does not pass signing secrets, does not call Release actions, does not tag, and does not upload release assets.

- The zh_CN CI/package verification workflow is now present. It still needs a real GitHub Actions run before the result can be accepted.
- After the workflow completes, download and inspect the uploaded artifacts:
  - macOS `.app` staging and DMG package artifact.
  - Windows portable artifact and NSIS installer input/package artifact.
  - Linux AppDir/portable artifact, AppImage package artifact, generated tar.gz, and any deb package.
- Do not create a GitHub Release until macOS, Windows, and Linux package-content checks pass.
- Run a full plugin-loaded GUI QA pass before release:
  - About
  - Plugin Info with real plugin list
  - Save Snapshot
  - Save Mesh Attributes
  - Layer Dialog with loaded meshes
  - Filter Dock and high-frequency filter parameter panels
  - File dialogs and extension filters

## Current Recommendation

The work can enter the next phase: manually trigger the GitHub Actions zh_CN workflow and inspect downloaded artifacts. It should not yet create a formal GitHub Release. The remaining work is CI result review, package-content inspection, and a full plugin-loaded GUI QA pass.
