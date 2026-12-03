// SPDX-License-Identifier: GPL-2.0+
/*
 * (C) Copyright 2022 Rockchip Electronics Co., Ltd.
 */

#include <dm.h>
#include <ram.h>
#include <asm/arch-rockchip/sdram.h>

/* The DDR init blob stores the DRAM layout in PMU GRF OS_REG2/OS_REG3 */
#define PMU_GRF_BASE			0xff020000
#define OS_REG2_REG			0x208

static int rv1106_dmc_get_info(struct udevice *dev, struct ram_info *info)
{
	info->base = CFG_SYS_SDRAM_BASE;
	info->size = rockchip_sdram_size(PMU_GRF_BASE + OS_REG2_REG);

	return 0;
}

static struct ram_ops rv1106_dmc_ops = {
	.get_info = rv1106_dmc_get_info,
};

static const struct udevice_id rv1106_dmc_ids[] = {
	{ .compatible = "rockchip,rv1106-dmc" },
	{ }
};

U_BOOT_DRIVER(rockchip_rv1106_dmc) = {
	.name = "rockchip_rv1106_dmc",
	.id = UCLASS_RAM,
	.of_match = rv1106_dmc_ids,
	.ops = &rv1106_dmc_ops,
};
