// SPDX-License-Identifier: GPL-2.0-only
/*
 * MediaTek MT6768 APMIXEDSYS clocks.
 *
 * PLL register geometry follows the MT6768 hardware data used by the
 * MediaTek 6.6 device-modules tree.  PLLs are deliberately read-only:
 * supported frequency ranges and divider tables have not been validated
 * for this device, so this provider must not program new PLL rates.
 */
#include <linux/clk-provider.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>

#include <dt-bindings/clock/mediatek,mt6768-clock.h>

#include "clk-gate.h"
#include "clk-mtk.h"
#include "clk-pll.h"

static const struct clk_ops mt6768_pll_read_only_ops = {
	.is_prepared = mtk_pll_is_prepared,
	.prepare = mtk_pll_prepare,
	.unprepare = mtk_pll_unprepare,
	.recalc_rate = mtk_pll_recalc_rate,
};

/*
 * fmin/fmax and div_table are intentionally unset.  The read-only ops
 * expose the programmed hardware rate but cannot change a PLL frequency.
 */
static const struct mtk_pll_data mt6768_plls[] = {
	{
		.id = CLK_APMIXED_ARMPLL,
		.name = "armpll",
		.reg = 0x0208,
		.pwr_reg = 0x0214,
		.en_mask = BIT(0),
		.pd_reg = 0x020c,
		.pd_shift = 24,
		.pcw_reg = 0x020c,
		.pcwbits = 22,
		.pcwibits = 8,
		.flags = PLL_AO,
		.rst_bar_mask = BIT(23),
		.ops = &mt6768_pll_read_only_ops,
	},
	{
		.id = CLK_APMIXED_ARMPLL_L,
		.name = "armpll_l",
		.reg = 0x0218,
		.pwr_reg = 0x0224,
		.en_mask = BIT(0),
		.pd_reg = 0x021c,
		.pd_shift = 24,
		.pcw_reg = 0x021c,
		.pcwbits = 22,
		.pcwibits = 8,
		.flags = PLL_AO,
		.rst_bar_mask = BIT(23),
		.ops = &mt6768_pll_read_only_ops,
	},
	{
		.id = CLK_APMIXED_CCIPLL,
		.name = "ccipll",
		.reg = 0x0228,
		.pwr_reg = 0x0234,
		.en_mask = BIT(0),
		.pd_reg = 0x022c,
		.pd_shift = 24,
		.pcw_reg = 0x022c,
		.pcwbits = 22,
		.pcwibits = 8,
		.flags = PLL_AO,
		.rst_bar_mask = BIT(23),
		.ops = &mt6768_pll_read_only_ops,
	},
	{
		.id = CLK_APMIXED_UNIV2PLL,
		.name = "univ2pll",
		.reg = 0x0238,
		.pwr_reg = 0x0244,
		.en_mask = BIT(0),
		.pd_reg = 0x023c,
		.pd_shift = 24,
		.pcw_reg = 0x023c,
		.pcwbits = 22,
		.pcwibits = 8,
		.flags = HAVE_RST_BAR,
		.rst_bar_mask = BIT(23),
		.ops = &mt6768_pll_read_only_ops,
	},
	{
		.id = CLK_APMIXED_MFGPLL,
		.name = "mfgpll",
		.reg = 0x0248,
		.pwr_reg = 0x0254,
		.en_mask = BIT(0),
		.pd_reg = 0x024c,
		.pd_shift = 24,
		.pcw_reg = 0x024c,
		.pcwbits = 22,
		.pcwibits = 8,
		.rst_bar_mask = BIT(23),
		.ops = &mt6768_pll_read_only_ops,
	},
	{
		.id = CLK_APMIXED_MAINPLL,
		.name = "mainpll",
		.reg = 0x0258,
		.pwr_reg = 0x0264,
		.en_mask = BIT(0),
		.pd_reg = 0x025c,
		.pd_shift = 24,
		.pcw_reg = 0x025c,
		.pcwbits = 22,
		.pcwibits = 8,
		.flags = HAVE_RST_BAR | PLL_AO,
		.rst_bar_mask = BIT(23),
		.ops = &mt6768_pll_read_only_ops,
	},
	{
		.id = CLK_APMIXED_APLL1,
		.name = "apll1",
		.reg = 0x0308,
		.pwr_reg = 0x0318,
		.en_mask = BIT(0),
		.pd_reg = 0x030c,
		.pd_shift = 24,
		.tuner_reg = 0x0040,
		.tuner_en_reg = 0x000c,
		.pcw_reg = 0x0310,
		.pcwbits = 32,
		.pcwibits = 8,
		.rst_bar_mask = BIT(23),
		.ops = &mt6768_pll_read_only_ops,
	},
	{
		.id = CLK_APMIXED_MMPLL,
		.name = "mmpll",
		.reg = 0x031c,
		.pwr_reg = 0x0328,
		.en_mask = BIT(0),
		.pd_reg = 0x0320,
		.pd_shift = 24,
		.pcw_reg = 0x0320,
		.pcwbits = 22,
		.pcwibits = 8,
		.rst_bar_mask = BIT(23),
		.ops = &mt6768_pll_read_only_ops,
	},
	{
		.id = CLK_APMIXED_MPLL,
		.name = "mpll",
		.reg = 0x032c,
		.pwr_reg = 0x0338,
		.en_mask = BIT(0),
		.pd_reg = 0x0330,
		.pd_shift = 24,
		.pcw_reg = 0x0330,
		.pcwbits = 22,
		.pcwibits = 8,
		.flags = PLL_AO,
		.rst_bar_mask = BIT(23),
		.ops = &mt6768_pll_read_only_ops,
	},
	{
		.id = CLK_APMIXED_MSDCPLL,
		.name = "msdcpll",
		.reg = 0x033c,
		.pwr_reg = 0x0348,
		.en_mask = BIT(0),
		.pd_reg = 0x0340,
		.pd_shift = 24,
		.pcw_reg = 0x0340,
		.pcwbits = 22,
		.pcwibits = 8,
		.rst_bar_mask = BIT(23),
		.ops = &mt6768_pll_read_only_ops,
	},
};

static const struct mtk_gate_regs mt6768_apmixed_cg_regs = {
	.set_ofs = 0x14,
	.clr_ofs = 0x14,
	.sta_ofs = 0x14,
};

#define MT6768_APMIXED_GATE(_id, _name, _shift) \
	GATE_MTK(_id, _name, "clk26m", &mt6768_apmixed_cg_regs, _shift, \
		 &mtk_clk_gate_ops_no_setclr_inv)

static const struct mtk_gate mt6768_apmixed_gates[] = {
	MT6768_APMIXED_GATE(CLK_APMIXED_SSUSB26M, "apmixed_ssusb26m", 4),
	MT6768_APMIXED_GATE(CLK_APMIXED_APPLL26M, "apmixed_appll26m", 5),
	MT6768_APMIXED_GATE(CLK_APMIXED_MIPIC0_26M, "apmixed_mipic026m", 6),
	MT6768_APMIXED_GATE(CLK_APMIXED_MDPLLGP26M, "apmixed_mdpll26m", 7),
	MT6768_APMIXED_GATE(CLK_APMIXED_MMSYS_F26M, "apmixed_mmsys26m", 8),
	MT6768_APMIXED_GATE(CLK_APMIXED_UFS26M, "apmixed_ufs26m", 9),
	MT6768_APMIXED_GATE(CLK_APMIXED_MIPIC1_26M, "apmixed_mipic126m", 11),
	MT6768_APMIXED_GATE(CLK_APMIXED_MEMPLL26M, "apmixed_mempll26m", 13),
	MT6768_APMIXED_GATE(CLK_APMIXED_CLKSQ_LVPLL_26M, "apmixed_lvpll26m", 14),
	MT6768_APMIXED_GATE(CLK_APMIXED_MIPID0_26M, "apmixed_mipid026m", 16),
};

static int mt6768_apmixed_probe(struct platform_device *pdev)
{
	struct device_node *node = pdev->dev.of_node;
	struct clk_hw_onecell_data *clk_data;
	int ret;

	clk_data = mtk_alloc_clk_data(CLK_APMIXED_MIPID0_26M + 1);
	if (!clk_data)
		return -ENOMEM;

	ret = mtk_clk_register_plls(node, mt6768_plls,
				    ARRAY_SIZE(mt6768_plls), clk_data);
	if (ret)
		goto free_clk_data;

	ret = mtk_clk_register_gates(&pdev->dev, node, mt6768_apmixed_gates,
				     ARRAY_SIZE(mt6768_apmixed_gates), clk_data);
	if (ret)
		goto unregister_plls;

	ret = of_clk_add_hw_provider(node, of_clk_hw_onecell_get, clk_data);
	if (ret)
		goto unregister_gates;

	platform_set_drvdata(pdev, clk_data);

	return 0;

unregister_gates:
	mtk_clk_unregister_gates(mt6768_apmixed_gates,
				 ARRAY_SIZE(mt6768_apmixed_gates), clk_data);
unregister_plls:
	mtk_clk_unregister_plls(mt6768_plls, ARRAY_SIZE(mt6768_plls), clk_data);
free_clk_data:
	mtk_free_clk_data(clk_data);
	return ret;
}

static int mt6768_apmixed_remove(struct platform_device *pdev)
{
	struct clk_hw_onecell_data *clk_data = platform_get_drvdata(pdev);
	struct device_node *node = pdev->dev.of_node;

	of_clk_del_provider(node);
	mtk_clk_unregister_gates(mt6768_apmixed_gates,
				 ARRAY_SIZE(mt6768_apmixed_gates), clk_data);
	mtk_clk_unregister_plls(mt6768_plls, ARRAY_SIZE(mt6768_plls), clk_data);
	mtk_free_clk_data(clk_data);

	return 0;
}

static const struct of_device_id mt6768_apmixed_of_match[] = {
	{ .compatible = "mediatek,mt6768-apmixedsys" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, mt6768_apmixed_of_match);

static struct platform_driver mt6768_apmixed_driver = {
	.probe = mt6768_apmixed_probe,
	.remove = mt6768_apmixed_remove,
	.driver = {
		.name = "clk-mt6768-apmixedsys",
		.of_match_table = mt6768_apmixed_of_match,
	},
};
module_platform_driver(mt6768_apmixed_driver);

MODULE_DESCRIPTION("MediaTek MT6768 APMIXEDSYS clocks");
MODULE_LICENSE("GPL");
