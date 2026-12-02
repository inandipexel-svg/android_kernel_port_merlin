// SPDX-License-Identifier: GPL-2.0
/*
 * MediaTek MT6768 pin controller
 *
 * Pin and register data derived from the MT6768 vendor kernel.
 */

#include <linux/module.h>
#include "pinctrl-mtk-mt6768.h"
#include "pinctrl-paris.h"

#define PIN_FIELD_BASE(s_pin, e_pin, i_base, s_addr, x_addrs, s_bit, x_bits) \
	PIN_FIELD_CALC(s_pin, e_pin, i_base, s_addr, x_addrs, s_bit, x_bits, \
		       32, 0)

#define PINS_FIELD_BASE(s_pin, e_pin, i_base, s_addr, x_addrs, s_bit, x_bits) \
	PIN_FIELD_CALC(s_pin, e_pin, i_base, s_addr, x_addrs, s_bit, x_bits, \
		       32, 1)

static const struct mtk_pin_reg_calc mt6768_reg_cals[PINCTRL_PIN_REG_MAX] = {
	[PINCTRL_PIN_REG_MODE] = MTK_RANGE(mt6768_pin_mode_range),
	[PINCTRL_PIN_REG_DIR] = MTK_RANGE(mt6768_pin_dir_range),
	[PINCTRL_PIN_REG_DI] = MTK_RANGE(mt6768_pin_di_range),
	[PINCTRL_PIN_REG_DO] = MTK_RANGE(mt6768_pin_do_range),
	[PINCTRL_PIN_REG_SR] = MTK_RANGE(mt6768_pin_dir_range),
	[PINCTRL_PIN_REG_SMT] = MTK_RANGE(mt6768_pin_smt_range),
	[PINCTRL_PIN_REG_IES] = MTK_RANGE(mt6768_pin_ies_range),
	[PINCTRL_PIN_REG_PU] = MTK_RANGE(mt6768_pin_pu_range),
	[PINCTRL_PIN_REG_PD] = MTK_RANGE(mt6768_pin_pd_range),
	[PINCTRL_PIN_REG_DRV] = MTK_RANGE(mt6768_pin_drv_range),
	[PINCTRL_PIN_REG_PUPD] = MTK_RANGE(mt6768_pin_pupd_range),
	[PINCTRL_PIN_REG_R0] = MTK_RANGE(mt6768_pin_r0_range),
	[PINCTRL_PIN_REG_R1] = MTK_RANGE(mt6768_pin_r1_range),
};

/*
 * The order must match the MT6768 pinctrl register windows: GPIO followed
 * by the eight IOCFG banks. The DT node must expose these as named resources.
 */
static const char * const mt6768_pinctrl_base_names[] = {
	"gpio", "iocfg_lt", "iocfg_lm", "iocfg_lb", "iocfg_bl",
	"iocfg_rm", "iocfg_rb", "iocfg_rt", "iocfg_tl",
};

static const struct mtk_eint_hw mt6768_eint_hw = {
	.port_mask = 7,
	.ports = 6,
	.ap_num = 212,
	.db_cnt = 13,
};

static const struct mtk_pin_soc mt6768_data = {
	.reg_cal = mt6768_reg_cals,
	.pins = mtk_pins_mt6768,
	.npins = ARRAY_SIZE(mtk_pins_mt6768),
	.ngrps = ARRAY_SIZE(mtk_pins_mt6768),
	.nfuncs = 8,
	.eint_hw = &mt6768_eint_hw,
	.gpio_m = 0,
	.base_names = mt6768_pinctrl_base_names,
	.nbase_names = ARRAY_SIZE(mt6768_pinctrl_base_names),
	.bias_set_combo = mtk_pinconf_bias_set_combo,
	.bias_get_combo = mtk_pinconf_bias_get_combo,
	.drive_set = mtk_pinconf_drive_set_raw,
	.drive_get = mtk_pinconf_drive_get_raw,
};

static const struct of_device_id mt6768_pinctrl_of_match[] = {
	{ .compatible = "mediatek,mt6768-pinctrl", .data = &mt6768_data },
	{ }
};

static struct platform_driver mt6768_pinctrl_driver = {
	.driver = {
		.name = "mt6768-pinctrl",
		.of_match_table = mt6768_pinctrl_of_match,
	},
	.probe = mtk_paris_pinctrl_probe,
};

static int __init mt6768_pinctrl_init(void)
{
	return platform_driver_register(&mt6768_pinctrl_driver);
}
arch_initcall(mt6768_pinctrl_init);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("MediaTek MT6768 pin controller");
