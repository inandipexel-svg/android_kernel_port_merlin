/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef __SOC_MEDIATEK_MT6768_PM_DOMAINS_H
#define __SOC_MEDIATEK_MT6768_PM_DOMAINS_H

#include "mtk-pm-domains.h"
#include <dt-bindings/power/mediatek,mt6768-power-controller.h>

/*
 * MT6768 MTCMOS bus-protection masks.
 *
 * Register offsets and masks are taken from the MT6768 platform data in
 * the MediaTek 6.6 device-modules tree.  The enable-register readback is
 * retained because this SoC's vendor implementation retries it before
 * polling the status register.
 */
#define MT6768_TOP_AXI_PROT_EN_INFRA_1_MD	BIT(7)
#define MT6768_TOP_AXI_PROT_EN_INFRA_2_MD	(BIT(3) | BIT(4))
#define MT6768_TOP_AXI_PROT_EN_INFRA_3_MD	BIT(6)
#define MT6768_TOP_AXI_PROT_EN_INFRA_CONN	BIT(13)
#define MT6768_TOP_AXI_PROT_EN_INFRA_CONN_2ND	BIT(18)
#define MT6768_TOP_AXI_PROT_EN_INFRA_1_CONN	(BIT(14) | BIT(16))
#define MT6768_TOP_AXI_PROT_EN_INFRA_MM_DISP	(BIT(19) | BIT(20) | BIT(30) | BIT(31))
#define MT6768_TOP_AXI_PROT_EN_INFRA_MM_2_DISP	(BIT(16) | BIT(17))
#define MT6768_TOP_AXI_PROT_EN_INFRA_DISP	(BIT(10) | BIT(11))
#define MT6768_TOP_AXI_PROT_EN_INFRA_DISP_2ND	(BIT(1) | BIT(2))
#define MT6768_TOP_AXI_PROT_EN_INFRA_MFG	BIT(25)
#define MT6768_TOP_AXI_PROT_EN_INFRA_MFG_2ND	(BIT(21) | BIT(22))
#define MT6768_TOP_AXI_PROT_EN_INFRA_ISP	BIT(20)
#define MT6768_TOP_AXI_PROT_EN_SMI_ISP_2ND	BIT(2)
#define MT6768_TOP_AXI_PROT_EN_INFRA_0_CAM	(BIT(19) | BIT(21))
#define MT6768_TOP_AXI_PROT_EN_INFRA_2_CAM	BIT(20)
#define MT6768_TOP_AXI_PROT_EN_SMI_CAM	BIT(3)
#define MT6768_TOP_AXI_PROT_EN_INFRA_MM_VENC	BIT(31)
#define MT6768_TOP_AXI_PROT_EN_SMI_VENC	BIT(4)
#define MT6768_TOP_AXI_PROT_EN_INFRA_MM_VDEC	BIT(30)
#define MT6768_TOP_AXI_PROT_EN_SMI_VDEC	BIT(1)

#define MT6768_INFRA_PROT(_mask, _set, _clr, _en, _sta) \
	BUS_PROT_WR_IGN_EN(_mask, _set, _clr, _en, _sta)

#define MT6768_SMI_PROT(_mask) \
	BUS_PROT_WR_IGN_EN(_mask, 0x03c4, 0x03c8, 0x03c0, 0x03c0)

/* All MT6768 domains expose status at SPM_PWR_STATUS / _2ND. */
#define MT6768_SPM_STATUS_OFF	0x0180
#define MT6768_SPM_STATUS_2ND_OFF	0x0184

static const struct scpsys_domain_data scpsys_domain_data_mt6768[] = {
	[MT6768_POWER_DOMAIN_MD1] = {
		.name = "md1",
		.sta_mask = BIT(0),
		.ctl_offs = 0x0320,
		.pwr_sta_offs = MT6768_SPM_STATUS_OFF,
		.pwr_sta2nd_offs = MT6768_SPM_STATUS_2ND_OFF,
		.bp_infracfg = {
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_1_MD,
					 0x02a0, 0x02a4, 0x0220, 0x0228),
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_2_MD,
					 0x02a0, 0x02a4, 0x0220, 0x0228),
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_3_MD,
					 0x02a8, 0x02ac, 0x0220, 0x0258),
		},
		/*
		 * The vendor driver has additional modem-specific operations.
		 * Keep the domain in its firmware-established state and prevent
		 * generic genpd from powering it off until those operations exist.
		 */
		.caps = MTK_SCPD_BYPASS_INIT_ON | MTK_SCPD_ALWAYS_ON,
	},
	[MT6768_POWER_DOMAIN_CONN] = {
		.name = "conn",
		.sta_mask = BIT(1),
		.ctl_offs = 0x032c,
		.pwr_sta_offs = MT6768_SPM_STATUS_OFF,
		.pwr_sta2nd_offs = MT6768_SPM_STATUS_2ND_OFF,
		.bp_infracfg = {
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_CONN,
					 0x02a0, 0x02a4, 0x0220, 0x0228),
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_CONN_2ND,
					 0x02a8, 0x02ac, 0x0250, 0x0258),
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_1_CONN,
					 0x02a0, 0x02a4, 0x0220, 0x0228),
		},
		.caps = MTK_SCPD_BYPASS_INIT_ON,
	},
	[MT6768_POWER_DOMAIN_MM] = {
		.name = "mm",
		.sta_mask = BIT(5),
		.ctl_offs = 0x030c,
		.pwr_sta_offs = MT6768_SPM_STATUS_OFF,
		.pwr_sta2nd_offs = MT6768_SPM_STATUS_2ND_OFF,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.bp_infracfg = {
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_MM_DISP,
					 0x02a8, 0x02ac, 0x0250, 0x0258),
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_MM_2_DISP,
					 0x02a8, 0x02ac, 0x0250, 0x0258),
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_DISP,
					 0x02a0, 0x02a4, 0x0220, 0x0228),
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_DISP_2ND,
					 0x02a0, 0x02a4, 0x0220, 0x0228),
		},
	},
	[MT6768_POWER_DOMAIN_MFG] = {
		.name = "mfg",
		.sta_mask = BIT(11),
		.ctl_offs = 0x0338,
		.pwr_sta_offs = MT6768_SPM_STATUS_OFF,
		.pwr_sta2nd_offs = MT6768_SPM_STATUS_2ND_OFF,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.bp_infracfg = {
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_MFG,
					 0x02a0, 0x02a4, 0x0220, 0x0228),
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_MFG_2ND,
					 0x02a0, 0x02a4, 0x0220, 0x0228),
		},
		.caps = MTK_SCPD_BYPASS_INIT_ON,
	},
	[MT6768_POWER_DOMAIN_ISP] = {
		.name = "isp",
		.sta_mask = BIT(6),
		.ctl_offs = 0x0308,
		.pwr_sta_offs = MT6768_SPM_STATUS_OFF,
		.pwr_sta2nd_offs = MT6768_SPM_STATUS_2ND_OFF,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.bp_infracfg = {
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_ISP,
					 0x02a8, 0x02ac, 0x0250, 0x0258),
		},
		.bp_smi = {
			MT6768_SMI_PROT(MT6768_TOP_AXI_PROT_EN_SMI_ISP_2ND),
		},
	},
	[MT6768_POWER_DOMAIN_MFG_CORE0] = {
		.name = "mfg_core0",
		.sta_mask = BIT(12),
		.ctl_offs = 0x034c,
		.pwr_sta_offs = MT6768_SPM_STATUS_OFF,
		.pwr_sta2nd_offs = MT6768_SPM_STATUS_2ND_OFF,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.caps = MTK_SCPD_BYPASS_INIT_ON,
	},
	[MT6768_POWER_DOMAIN_MFG_CORE1] = {
		.name = "mfg_core1",
		.sta_mask = BIT(13),
		.ctl_offs = 0x0310,
		.pwr_sta_offs = MT6768_SPM_STATUS_OFF,
		.pwr_sta2nd_offs = MT6768_SPM_STATUS_2ND_OFF,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.caps = MTK_SCPD_BYPASS_INIT_ON,
	},
	[MT6768_POWER_DOMAIN_MFG_ASYNC] = {
		.name = "mfg_async",
		.sta_mask = BIT(14),
		.ctl_offs = 0x0334,
		.pwr_sta_offs = MT6768_SPM_STATUS_OFF,
		.pwr_sta2nd_offs = MT6768_SPM_STATUS_2ND_OFF,
		.caps = MTK_SCPD_BYPASS_INIT_ON,
	},
	[MT6768_POWER_DOMAIN_CAM] = {
		.name = "cam",
		.sta_mask = BIT(7),
		.ctl_offs = 0x0344,
		.pwr_sta_offs = MT6768_SPM_STATUS_OFF,
		.pwr_sta2nd_offs = MT6768_SPM_STATUS_2ND_OFF,
		.sram_pdn_bits = GENMASK(9, 8),
		.sram_pdn_ack_bits = GENMASK(13, 12),
		.bp_infracfg = {
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_0_CAM,
					 0x02a8, 0x02ac, 0x0250, 0x0258),
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_2_CAM,
					 0x02a0, 0x02a4, 0x0220, 0x0228),
		},
		.bp_smi = {
			MT6768_SMI_PROT(MT6768_TOP_AXI_PROT_EN_SMI_CAM),
		},
	},
	[MT6768_POWER_DOMAIN_VENC] = {
		.name = "venc",
		.sta_mask = BIT(9),
		.ctl_offs = 0x0304,
		.pwr_sta_offs = MT6768_SPM_STATUS_OFF,
		.pwr_sta2nd_offs = MT6768_SPM_STATUS_2ND_OFF,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.bp_infracfg = {
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_MM_VENC,
					 0x02a8, 0x02ac, 0x0250, 0x0258),
		},
		.bp_smi = {
			MT6768_SMI_PROT(MT6768_TOP_AXI_PROT_EN_SMI_VENC),
		},
	},
	[MT6768_POWER_DOMAIN_VDEC] = {
		.name = "vdec",
		.sta_mask = BIT(8),
		.ctl_offs = 0x0370,
		.pwr_sta_offs = MT6768_SPM_STATUS_OFF,
		.pwr_sta2nd_offs = MT6768_SPM_STATUS_2ND_OFF,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.bp_infracfg = {
			MT6768_INFRA_PROT(MT6768_TOP_AXI_PROT_EN_INFRA_MM_VDEC,
					 0x02a8, 0x02ac, 0x0250, 0x0258),
		},
		.bp_smi = {
			MT6768_SMI_PROT(MT6768_TOP_AXI_PROT_EN_SMI_VDEC),
		},
	},
};

static const struct scpsys_soc_data mt6768_scpsys_data = {
	.domains_data = scpsys_domain_data_mt6768,
	.num_domains = ARRAY_SIZE(scpsys_domain_data_mt6768),
};

#endif /* __SOC_MEDIATEK_MT6768_PM_DOMAINS_H */
