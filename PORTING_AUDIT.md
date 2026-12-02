# MT6768 Merlin Linux 6.6 Port — Initial Audit

Date: 2026-12-02

## Repositories and immutable audit points

- Target: `inandipexel-svg/android_kernel_port_merlin`
- Working branch: `port/debug`
- Target base: `android15-6.6-lts`
- Target base commit: `d721dcfff85370489f3e088eb006b7dc35b781db`
- Target tree: Android Common Kernel 6.6; top-level Makefile reports Linux 6.6.141.
- Device reference: `inandipexel-svg/Astralis_kernel_xiaomi_mt6768`, branch `main`
- Device reference commit: `f4bdab455b4349abf984f24d436d051e7e05e76b`
- Device reference tree: Linux 4.19.325.

## Confirmed structural gap

The target is a generic Android Common 6.6 tree, not a populated MT6768 device kernel. Its `arch/arm64/boot/dts/mediatek` directory contains upstream-supported platforms, but no MT6768 or Merlin board DTS. Its `drivers/misc` directory has no `mediatek` vendor subtree. The existing `drivers/soc/mediatek` content is the generic upstream driver set and does not constitute the MT6768 vendor BSP.

Astralis contains the MT6768 vendor BSP under `drivers/misc/mediatek`, plus Merlin-specific device material:
- `arch/arm64/boot/dts/mediatek/merlin.dts`
- `arch/arm64/boot/dts/mediatek/merlin/cust.dtsi`
- MT6768 common DTS and board support files
- `arch/arm64/configs/vendor/mt6768_defconfig`
- `arch/arm64/configs/vendor/merlin.config`

The Merlin DTS describes board-specific peripherals and wiring (display, touch, NFC, fingerprint, charger, backlight, sensors and connectivity). It cannot be copied into the 6.6 tree as a standalone file: its labels, bindings, pinctrl definitions and referenced vendor drivers must be reconciled with the 6.6 device model.

## Build-system mismatch found

The current Kernel Builder `Astralis` branch is configured for the old 4.19 source:
- `KERNEL_SOURCE=https://github.com/inandipexel-svg/Astralis_kernel_xiaomi_mt6768`
- `KERNEL_SOURCE_BRANCH=mglru/experimental`
- `KERNEL_CONFIG_BASE=vendor/mt6768_defconfig`
- `KERNEL_CONFIG_FRAGMENT_DIR=vendor`

The workflow's push-trigger branch list does not include `port/debug`. A manual workflow dispatch defaults to the `xxksu` configuration, which still points to the 4.19 tree. Therefore a build must not be launched until a dedicated 6.6 builder configuration/dispatch path is added and verified; otherwise it would build the wrong source and config layout.

## Porting constraints

1. Keep the Android Common 6.6 core as the target. Do not transplant the 4.19 kernel core wholesale.
2. Port device support in dependency order: SoC infrastructure and bindings; clocks/resets/pinctrl/PMIC/regulators/interrupts/IOMMU; storage and power/thermal; display/touch/input; audio/camera/sensors; connectivity/modem; board DTS and config integration.
3. Each vendor driver must be audited for 4.19-to-6.6 API and framework changes before integration. Preserve only hardware-relevant Merlin/MT6768 support.
4. Treat firmware, proprietary userspace HALs and vendor ABI as external compatibility dependencies. Do not copy userspace HALs into the kernel source.
5. Add the Merlin DTB/DTBO build targets and a 6.6-specific defconfig only after their dependencies are present.
6. Validate incrementally with the dedicated Kernel Builder configuration; do not claim boot compatibility from a successful compile alone.

## Initial status

- Repository/branch identity: verified.
- Kernel versions: verified (target 6.6.141; reference 4.19.325).
- Missing target device BSP/DTS: verified.
- Builder currently targets 4.19: verified.
- No device-driver source has yet been transplanted. This document records the initial findings, not a completed port.
