# Merlin Linux 6.6 Port — Initial Audit

## Repositories and fixed references

- Target: `inandipexel-svg/android_kernel_port_merlin`
- Working branch: `port/debug`
- Target branch base: `android15-6.6-lts`
- Source of Merlin-specific reference material: `inandipexel-svg/Astralis_kernel_xiaomi_mt6768`, branch `main`
- Target branch initial commit: `d721dcfff85370489f3e088eb006b7dc35b781db`
- Astralis reference HEAD at audit time: `f4bdab455b4349abf984f24d436d051e7e05e76b`

## Important version provenance

The target branch's current `Makefile` reports Linux **6.6.141**. Its first parent, `f34e376a02300cb877fb9432cdde17ef0667fb94`, reports **6.6.56**. The current branch tip is a merge of `android15-6.6-lts` with Android common, so the working tree is no longer a pristine 6.6.56 snapshot. Keep this distinction explicit in future commits and build metadata.

## Initial compatibility findings

1. The target tree has the generic upstream MediaTek framework, including generic MediaTek clock, pinctrl, SoC, thermal, DRM and ASoC directories.
2. The target does **not** currently contain Astralis' vendor `drivers/misc/mediatek` tree.
3. The target's upstream `arch/arm64/boot/dts/mediatek` directory does not contain Merlin/MT6768 board files. Its Makefile has no Merlin DTB entry; no Merlin defconfig is present under `arch/arm64/configs`.
4. The generic target MediaTek clock and pinctrl Makefiles do not list MT6768-specific implementations. Generic subsystem presence must not be mistaken for MT6768 hardware support.
5. Astralis contains Merlin-specific board data in `arch/arm64/boot/dts/mediatek/merlin.dts` and `arch/arm64/boot/dts/mediatek/merlin/cust.dtsi`. The SoC-level vendor description is in `arch/arm64/boot/dts/mediatek/mt6768.dts` (not a standalone `mt6768.dtsi`). The board overlay references Xiaomi/MTK nodes and peripherals including display, touch, NFC, fingerprint, charging, PMIC, GPIO and connectivity.
6. The initial binding import added eight MT6768/PMIC definitions under `include/dt-bindings/{clock,pinctrl,mmc,memory,gce,soc,mfd}`. The MT6768 pin-function header uses the target tree's existing `mt65xx.h`; the GCE header dependency `mt6382-gce.h` was imported alongside it.
7. Astralis' `mt6768.dts` also includes `dt-bindings/iio/mt635x-auxadc.h`, but that file was not found at the expected path in Astralis during this pass. Resolve its actual origin before trying to compile the imported DTS.
8. The Android HALs are userspace components and are not kernel drivers. Their compatibility must be handled separately against the target Android vendor image and kernel UAPI; they must not be copied into the kernel tree as if they were drivers.

## Work committed on `port/debug`

### MT6768 pinctrl groundwork

- Added the MT6768 pin description/register tables from Astralis as `drivers/pinctrl/mediatek/pinctrl-mtk-mt6768.h`.
- Added a Linux 6.6-style platform driver in `drivers/pinctrl/mediatek/pinctrl-mt6768.c`, using the target tree's Paris pinctrl probe contract and match-data flow.
- Added `CONFIG_PINCTRL_MT6768` and the corresponding Kbuild object entry.
- The driver declares the nine register windows in the order GPIO, IOCFG_LT, IOCFG_LM, IOCFG_LB, IOCFG_BL, IOCFG_RM, IOCFG_RB, IOCFG_RT and IOCFG_TL.
- **Not yet runtime-integrated:** Astralis' MT6768 DTS uses the legacy `reg_bases` phandle property. Linux 6.6's Paris probe maps named platform resources via `reg-names`; the DTS node must be converted to matching `reg`/`reg-names` resources before this driver can bind successfully.
- The pinctrl code has not yet been compiled. Treat this as a source-port step, not a validated driver.

## Porting order

- Establish the target boot/build contract and device-specific defconfig.
- Map the MT6768 SoC foundation: DTSI, clocks, pinctrl, interrupt controller, regulators/PMIC, power domains, thermal, watchdog, timers and reserved memory.
- Port and adapt required MediaTek vendor subsystems from Astralis, resolving Linux 6.6 API changes rather than bulk-copying the 4.19 tree.
- Add Merlin board DTS and peripheral configuration only after the underlying bindings/drivers exist.
- Integrate display/touch/camera/audio/storage/connectivity/charging and Android vendor interfaces in dependency order.
- Add reproducible build configuration and run compile validation before any device flash testing.

## Safety of changes

The initial DT-binding groundwork and MT6768 pinctrl driver/Kconfig/Kbuild integration are committed. The pinctrl port is not compile-validated, and the MT6768 DTS/SoC clock, PMIC, power-domain and vendor-driver integration remain incomplete. Do not claim the device port is bootable until a target-specific kernel has compiled and been tested on Merlin.


### MT6768 pinctrl PM integration

- Added `mtk_paris_pinctrl_pm_ops` to the MT6768 platform driver, matching the Linux 6.6 MT8183 Paris driver pattern so EINT suspend/resume callbacks are wired when the controller is active.
- Commit: `f0b175b8966945c34b3ab60b15ee6b8e5db2f207`.
- This is source integration only; no compile or device validation has been run.


### MT635x AUXADC binding dependency

- Imported `include/dt-bindings/iio/mt635x-auxadc.h` from Astralis because the MT6768 SoC DTS includes it and the target 6.6 tree did not contain this binding.
- Commit: `6cdadecc7db6d3464b7e7a8eace8732c390cbf52`.
- This resolves a DTS preprocessing dependency only; it does not add the MT6358 PMIC/IIO driver or validate the SoC DTS.


## Clock and MMC API audit (next porting blockers)

- Astralis has a complete MT6768 CCF source at `drivers/clk/mediatek/clk-mt6768.c` plus `clk-mt6768-pg.c/.h`. This is a useful hardware register/clock-tree reference, but it is not drop-in compatible with the target 6.6 clock framework: the 4.19 source uses `struct clk_onecell_data`, `of_clk_add_provider()` and older `mtk_clk_register_*()` signatures, while the target uses `struct clk_hw_onecell_data`, `of_clk_add_hw_provider()` and device-aware registration APIs. Port the provider interfaces and each clock domain deliberately; do not bulk-copy the 4.19 clock file.
- **MMC compatible added:** `drivers/mmc/host/mtk-sd.c` now matches `mediatek,mt6768-mmc` and reuses the target 6.6 MT6779 compatibility profile. This profile is grounded in Astralis' MT6768 `mtk-sd.c`, where the MT6768-specific structure has the same `clk_div_bits`, pad-tune register, async FIFO, data-tuning, busy-check, stop-clock-fix, RX-enhance and 64 GB capability values. The 6.6-only `recheck_sdio_irq` setting remains `false`, matching the target's MT6779 profile. Commit: `bd92816c462bc41772c552e015dcefac5ca91275`.
- **Not yet validated:** the target still has no Merlin/MT6768 DTS or board defconfig, and no compile/device test has been run. The MMC compatible match is only useful once the eventual DTS node uses this binding and its clocks, resets, pinctrl and regulators are correctly wired.
- The missing `mt635x-auxadc.h` include used by the MT6768 SoC DTS has now been imported; PMIC/IIO driver support and the rest of the DTS dependencies remain outstanding.


## Follow-up subsystem and builder audit

### Subsystems with an existing compatible fallback

- **System timer:** Astralis' MT6768 DTS lists `mediatek,mt6768-timer` followed by `mediatek,mt6765-timer`. The target 6.6 `timer-mediatek.c` registers the `mediatek,mt6765-timer` fallback, so no duplicate MT6768 alias was added. The DT clock provider and timer node still need end-to-end validation.
- **Watchdog/toprgu:** Astralis' MT6768 DTS lists `mediatek,mt6768-wdt` and the fallback `mediatek,mt6589-wdt`. The target 6.6 watchdog driver already matches `mediatek,mt6589-wdt`; no speculative profile was added. Its target reset-controller integration and DTS resources still need validation.
- **PMIC child:** the target already contains MT6358 MFD and regulator support. This does not by itself provide the MT6768 PMIC wrapper master required to communicate with that PMIC.

### Subsystems requiring an MT6768-specific port

- **PMIC wrapper:** Astralis uses `mediatek,mt6768-pwrap` around an MT6358 PMIC. The target wrapper driver has MT6765/MT6779 master profiles but no MT6768 match. The legacy MT6768 wrapper HAL has a distinct register layout and initialization path (including SI sample control and additional WACS/P2P/MD32 paths); it is not safe to alias the MT6765 or MT6779 profile. A dedicated 6.6 master profile and initialization path are required.
- **IOMMU/M4U:** Astralis' SoC DTS exposes legacy nodes with `mediatek,iommu_v0` and `mediatek,m4u`. The target's upstream `mtk_iommu` driver has no MT6768 data or compatible entry and is designed around different platform data. The larb topology, port mapping and register generation must be identified before adding a binding; no MT6779 alias was added.
- **Power domains:** neither target `mtk-scpsys.c` nor `mtk-pm-domains.c` has MT6768 data. Astralis' `clk-mt6768-pg.c` contains vendor-specific MTCMOS and bus-protection sequences, so it cannot be represented by blindly reusing another SoC's genpd table. This remains a separate port.
- **Clock tree:** still the largest SoC-level blocker. The MT6768 4.19 provider must be split/adapted to 6.6 CCF interfaces and the target's provider/reset model. No bulk-copy or unsupported compatibility alias has been made.

### Builder compatibility gate

- The existing builder branch `inandipexel-svg/kernel_builder_mt6768:bore/v7.1` is still configured for the 4.19 Astralis source: its `config-ksun.env` points to `Astralis_kernel_xiaomi_mt6768:main` and uses `vendor/mt6768_defconfig` plus a `vendor/merlin.config` fragment.
- That profile cannot be used to build this 6.6 port. A separate 6.6 builder configuration/branch must point to `inandipexel-svg/android_kernel_port_merlin:port/debug` and use a new 6.6 Merlin defconfig after the SoC DT and required driver groundwork exists.
- No builder workflow has been dispatched. No compile or device validation has been performed.


## MT6768 clock provider integration

- Added `include/dt-bindings/clock/mediatek,mt6768-clock.h` and the MT6768 reset binding `include/dt-bindings/reset/mediatek,mt6768-resets.h`. These are separate modern bindings; the legacy `mt6768-clk.h` has not been overwritten.
- Added the 6.6-compatible TOPCKGEN driver in `drivers/clk/mediatek/clk-mt6768-topckgen.c`. The target 6.6 CCF already provides its required fixed/factor/mux/composite/gate helpers, the MFG mux notifier API, and the matching `mtk_clk_desc` callback fields.
- Added the 6.6-compatible INFRACFG-AO driver in `drivers/clk/mediatek/clk-mt6768-infracfg.c`. The target 6.6 reset controller exposes `mtk_register_reset_controller_with_dev()`, and the new reset binding supplies its MT6768 index map.
- Registered both objects under the new `CONFIG_COMMON_CLK_MT6768` option in the MediaTek clock Kconfig/Makefile.
- Source reference: `mt6768-mainline/linux` `cleanup` branch. These two providers were checked against the target 6.6 CCF structures/functions before integration; they have **not** been compiled or run.
- **APMIXEDSYS is intentionally not registered yet.** The available newer MT6768 PLL driver includes divider frequency tables explicitly labelled as educated guesses, and the target 6.6 PLL helper has an older data/API shape. APLL/ARMPLL/CCIPLL/MAINPLL/MFGPLL/MSDCPLL parameters must be validated against hardware/source data before enabling rate-setting operations.
- Consequently, the clock port remains incomplete: topckgen muxes have unresolved PLL parents until a safe APMIXEDSYS provider is added. The board DTS and its clock phandles are also not yet integrated.
- Relevant commits: TOPCKGEN `78ad52082b178a5ca7d43a8aae498d77d45f0fb4`; INFRACFG `19094255a340ebf7e8a739334062f89090d4f61c`; clock IDs `3639d1064f640df40fe1ed9c399df7a7018e97e1`; reset IDs `e5eec1084a49a97c7834bbf1659a674c204a0dd5`; Kconfig `f49ac4841a9e4b0b9ad61e6e7ea42975ef088278`; Makefile `d87fbad5e16a3d19afc41bc77fa61979438ec080`.


## MT6768 generic power-domain integration

- Added the modern 11-domain binding `include/dt-bindings/power/mediatek,mt6768-power-controller.h`, matching the IDs consumed by the current MT6768 DT description. This is intentionally distinct from the older Motorola 13-domain `mt6768-power.h` numbering.
- Added `drivers/pmdomain/mediatek/mt6768-pm-domains.h` and registered `mediatek,mt6768-power-controller` in the target generic `mtk-pm-domains.c` driver.
- Ported the MT6768 MTCMOS status masks, control offsets, SRAM power-down/ack masks, and multistep INFRA/SMI bus-protection masks from the MediaTek 6.6 device-modules MT6768 table. The modern ID mapping follows the Linux DT domain hierarchy: MD1, CONN, MM, MFG, ISP, MFG_CORE0, MFG_CORE1, MFG_ASYNC, CAM, VENC and VDEC.
- Extended generic bus-protection metadata with an optional enable-register offset and readback/retry sequence. Existing SoCs leave this field zero and retain their original behavior; MT6768 uses its exact EN/STA register pairs.
- Added `MTK_SCPD_BYPASS_INIT_ON` so selected MT6768 domains preserve the firmware-established state at provider registration. MD1 is also marked always-on because the vendor implementation has modem-specific operations not yet represented by the generic provider. No unverified external-buck isolation sequence was added.
- Commits: MT6768 domain table `43a0dfd1f1c28ec5f4faf45f2133cfb67a43a482`; power binding `74d9f764e0c41f5ddacf4d0b3d64d88fd9454e59`; generic domain support `7a38721766538cf4b6b5424e51564cf24ec58a3b`; core registration `6dbbb65c250bf0d4e99ab5bb29a16e7f02e5991f`.
- **Validation gap:** this is a source-level port only. No compile, devicetree schema check, or hardware power-cycle testing has been run. Domain behavior remains dependent on correct SPM/INFRA/SMI regmap nodes and the domain clock phandles in the final DTS. MD1 does not yet implement the vendor modem-specific power callbacks.


## MT6768 APMIXEDSYS provider (read-only PLLs)

- Added `drivers/clk/mediatek/clk-mt6768-apmixedsys.c` and registered it in the MT6768 clock Makefile.
- The PLL register offsets, power registers, PCW/post-divider registers, integer/fractional widths, and enable bits use the MT6768 hardware data from the MediaTek 6.6 device-modules source and the matching modern MT6768 clock description.
- Added per-PLL `ops` selection to the generic target PLL registration helper. MT6768 PLL entries use a read-only operations table (`is_prepared`, `prepare`, `unprepare`, `recalc_rate`) and deliberately omit `round_rate`/`set_rate`. This exposes the firmware-programmed PLL rates without allowing the unverified frequency tables to reprogram CPU, CCI or GPU clocks.
- Registered the ten PLL clocks and the ten APMIXED 26 MHz gates. The provider does not execute the extra global PLL handoff writes present in the 7.4 reference driver.
- Source checks: all ten APMIXED PLL IDs resolve in the imported MT6768 binding; the read-only operations table contains no `set_rate`; the provider object is present in the target Makefile.
- Commits: per-PLL operations support `4f76e6dad1c687f252fdbb50ab46d5674f767cff`; APMIXEDSYS driver `3155e5ec47a79b390ea1b1f78a384f4aa89ab158`; Makefile `c574994a844c5f9f9dee6088faad772da7b0ce62`.
- **Validation gap:** no compile or runtime clock measurement has been run. PLL PCW layout and tuner control have been checked against MT6768 sources, but must still be verified on hardware. Runtime rate changes are intentionally unavailable until safe OPP/frequency tables are sourced and checked.


## MT6768 PMIC wrapper integration

- Added `PWRAP_MT6768` and the `mediatek,mt6768-pwrap` match in `drivers/soc/mediatek/mtk-pmic-wrap.c`.
- The MT6768 descriptor follows the current Linux MT6768 implementation: it uses the `mt8186_regs` register layout, arbitration mask `0xfb27f`, INT0 mask `0xfffffffe`, INT1 mask `0x17ff`, and the MT8186 init-done capability (bit 22). This is corroborated by both the MT6768 mainline tree and the Motorola Linux 6.6 MediaTek driver data. The older Astralis 4.19 wrapper map is a different register layout and was deliberately not copied.
- Added MT6768 common clock initialization (RDDMY 8; PMIC DEW RDDMY 8; chip-select high/low extension values 0x88/0x55/3/0).
- The target 6.6 `mt8186_regs` table did not map two registers used by its own generic initialization path: `PWRAP_HIPRIO_ARB_EN` and `PWRAP_STAUPD_PRD`. Added their MT6768/MT8186 offsets (0x6c and 0x3c; the latter aliases STAUPD_CTRL). Without these mappings the generic init would write through an unmapped index (offset zero).
- Added `PWRAP_CAP_NO_SIDLY` for MT6768. The modern MT6768/MT8186 register table has no `PWRAP_SIDLY` entry; the generic 4-value SIDLY routine would otherwise write to its default zero offset (MUX_SEL). MT6768 preserves the sampling-delay state established by firmware instead of corrupting MUX_SEL. This behavior must still be checked on a cold boot.
- The Merlin DT includes `mt6358.dtsi` under the PWRAP node, providing the MT6358 PMIC child and AUXADC/regulator nodes. PWRAP runtime initialization and PMIC communication have not been tested.
- Commits: MT6768 type/profile and match `a8fe1081a2ae26e338910736fa675585dc15a628`; remove unsupported SIDLY/WDT1 capability `68c7fd769c97d78d4f4a6723e41687b225347221`; MT8186/MT6768 register map aliases `66d971312007696ef02220379d847122933b7b5d` and follow-up map placement/correction `da7ba7b934c1bbac71652d1099ff3b97f278624d`.
- **Validation gap:** no compile or hardware test has been performed. The generic SPI reset sequence and dual-I/O initialization still require device validation; PMIC security/cipher remains disabled, matching the upstream MT6358 capability profile.


## MT6768 M4U and SMI integration

- Added `M4U_MT6768`, `mt6768_data`, and the `mediatek,mt6768-m4u` match to the target 6.6 `drivers/iommu/mtk_iommu.c`. The platform data matches the MT6768 mainline description: 2-bit sub-communication ID, out-of-order writes and write throttling, shared page table, 35-bit page-table address support, Gen1 invalidation selector, one enabled bank, the 4 GiB single IOVA region and the four-entry linear community/sub-community mapping.
- Added the MT6768 SMI LARB profile and `mediatek,mt6768-smi-larb` match, plus the common Gen2/GALS profile and `mediatek,mt6768-smi-common` match in `drivers/memory/mtk-smi.c`. The common bus selection is LARB1 and LARB4, matching the modern MT6768 platform source.
- The SoC DTS already supplies the M4U node, its five LARB phandles, LARB IDs 0–4, the SMI common phandle and IOMMU consumer port IDs. These now have matching driver data and bindings.
- Relevant commits: M4U `1128beef4a10cdd8a180aea6103948b8bca47fc3`; SMI `3fc7fe0ffb1189b7c19bcb7108947ed252a2ef81`.
- **Validation gap:** no compile, IOMMU DMA test or camera/display/video exercise has run. The M4U/SMI runtime relationship also depends on target configuration enabling `CONFIG_MTK_IOMMU`, `CONFIG_MTK_SMI`, `CONFIG_IOMMU_DMA` and the relevant media drivers. The generic M4U and SMI profiles are based on the modern MT6768 upstream implementation; actual DMA mappings and faults remain to be tested.


## MT6768 MMSYS, display routing and peripheral clocks

- Added `drivers/soc/mediatek/mt6768-mmsys.h` with the MT6768 OVL/OVL_2L/RDMA/WDMA/COLOR/DITHER/DSI routing table and 31-entry reset translation table. It uses the MT6768 reset IDs already imported in `mediatek,mt6768-resets.h`.
- Extended the target `mtk_mmsys_driver_data` with optional `rst_tb` mapping and updated `mtk_mmsys_reset_update()` to validate the logical reset ID and translate it to its physical bank/bit. Added the `mediatek,mt6768-mmsys` match and the `clk-mt6768-mm` child clock driver registration.
- Added `clk-mt6768-mm.c` and its Kconfig/Makefile entries. The provider is a platform-ID driver, matching the child device registered by the MMSYS core.
- The MT6768 route header uses a single CCORR component ID; the target public DDP enum has `DDP_COMPONENT_CCORR` rather than `CCORR0`, so a narrowly scoped compatibility alias was added for route-table token concatenation. Route component IDs and reset IDs were statically checked against target headers: all resolve.
- Added MT6768 audio, camera, image, MCUCFG, MIPI and VDEC clock providers from the modern MT6768 source and registered dedicated Kconfig/Makefile options. Their OF compatible strings all match nodes in the target MT6768 DTSI. GCE is not registered as a standalone provider because its node already takes its named clock from the INFRACFG provider and the target CMDQ driver handles the MT8173-compatible fallback.
- Static clock-binding check: every used `CLK_*` ID from the ten MT6768 provider files resolves in `mediatek,mt6768-clock.h`; remaining regex-only matches are generic register macros such as `CLK_CFG_0` and `CLK_IS_CRITICAL`, not missing binding IDs.
- Commits: reset map header `1930e1fbc68caffccc7c4f153655926d652b8338`; MT6768 routing header `ac01c28182284e3c1fb26026633e8bf4264c27fa`; target MMSYS route/reset remapping `22b69cf63e88bcfd3a612af931e9877bbdad313d`, `d1e37c95d8d781dda872c8f05439ae2cb46142dc`, and CCORR compatibility alias `c7aa2c3b8888ca5cf8df83f23d7df993af08516f`; MM clock provider `1b7ccb18338ceb2e589edf38b72020fa7795bae4`, Kconfig `c5b72a8e760e6f2c46b4535b01b27a03ea34f63f`, Makefile `dd376fdb25a6cb72254e96ecf4fa6b84ecada4af`; audio/cam/img/mcu/mipi/vdec providers `05d4ecf91a5e73dd49bedc00fb205eadbc946023`, `36d5bb36549d17bc0caf60af86e396fb8987010d`, `17715460dc1f17046f3dffecd09e2e60ba40d82e`, `30c72778d6eab84c4c0489b54136de03e6287d9b`, `1ee82b4e94f3f9834e449d96d6bb117cf8635e94`, `26fa59469cf59750672b83d90151ba2142583b84`; peripheral Kconfig/Makefile `fbc3367048601f783106e151882927a58581199b` / `ce09eecd04505782cee8b8989f07affbd412ff3c`.
- **Validation gap:** no compile, dt-schema validation or display bring-up has been performed. The reset table and routes have only been checked for symbol/index consistency. The panel driver, DSI host, OVL/RDMA/COLOR blocks, DRM component graph and CMDQ event paths still require integration testing.
