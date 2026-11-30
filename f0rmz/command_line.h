/**
 * Copyright 2025 Clayton Craft
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef F0_COMMAND_LINE_H
#define F0_COMMAND_LINE_H

#include "lvgl/lvgl.h"
#include "../shared/cli_common.h"

typedef struct {
    bbx_cli_common_opts common;
    const char *config_file;
    /* Display rotation */
    lv_display_rotation_t rotation;
} f0_cli_opts;

void f0_cli_parse_opts(int argc, char *argv[], f0_cli_opts *opts);

#endif /* F0_COMMAND_LINE_H */
