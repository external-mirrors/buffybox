/**
 * Copyright 2025 Clayton Craft
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "command_line.h"
#include "../shared/log.h"

#include <fcntl.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void init_opts(f0_cli_opts *opts) {
    bbx_cli_init_common_opts(&opts->common);
    opts->config_file = NULL;
    opts->rotation = LV_DISPLAY_ROTATION_0;

    int fd_rotate = open("/sys/class/graphics/fbcon/rotate", O_RDONLY);
    if (fd_rotate < 0) {
        bbx_log(BBX_LOG_LEVEL_WARNING, "Can not open /sys/class/graphics/fbcon/rotate");
        return;
    }

    char buffer[3];
    int size = read(fd_rotate, buffer, sizeof(buffer));
    if (size != 2 || buffer[1] != '\n') {
        bbx_log(BBX_LOG_LEVEL_WARNING, "Unexpected value of /sys/class/graphics/fbcon/rotate");
        goto end;
    }

    switch (buffer[0]) {
    case '0':
        opts->rotation = LV_DISPLAY_ROTATION_0;
        break;
    case '1':
        opts->rotation = LV_DISPLAY_ROTATION_270;
        break;
    case '2':
        opts->rotation = LV_DISPLAY_ROTATION_180;
        break;
    case '3':
        opts->rotation = LV_DISPLAY_ROTATION_90;
        break;
    default:
        bbx_log(BBX_LOG_LEVEL_WARNING, "Unexpected value of /sys/class/graphics/fbcon/rotate");
        break;
    }

end:
    close(fd_rotate);
}

static void print_usage() {
    fprintf(stderr,
        "Usage: f0rmz [OPTION]\n"
        "\n"
        "  -C, --config              Path to form configuration file\n"
        "  -g, --geometry=NxM[@X,Y]  Force display size and offset\n"
        "  -d, --dpi=N               Override display DPI\n"
        "  -r, --rotate=[0-3]        Rotate the UI to the given orientation. The\n"
        "                            values match the ones provided by the kernel in\n"
        "                            /sys/class/graphics/fbcon/rotate.\n"
        "                            * 0 - normal orientation (0 degree)\n"
        "                            * 1 - clockwise orientation (90 degrees)\n"
        "                            * 2 - upside down orientation (180 degrees)\n"
        "                            * 3 - counterclockwise orientation (270 degrees)\n"
        "  -h, --help                Show this help\n"
        "  -v, --verbose             Enable verbose logging\n"
        "  -V, --version             Show version\n");
}

void f0_cli_parse_opts(int argc, char *argv[], f0_cli_opts *opts) {
    init_opts(opts);

    struct option long_opts[] = {
        { "config",   required_argument, NULL, 'C' },
        { "geometry", required_argument, NULL, 'g' },
        { "dpi",      required_argument, NULL, 'd' },
        { "rotate",   required_argument, NULL, 'r' },
        { "help",     no_argument,       NULL, 'h' },
        { "verbose",  no_argument,       NULL, 'v' },
        { "version",  no_argument,       NULL, 'V' },
        { NULL, 0, NULL, 0 }
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "C:g:d:r:hvV", long_opts, NULL)) != -1) {
        switch (opt) {
        case 'C':
            opts->config_file = optarg;
            break;
        case 'g':
            if (bbx_cli_parse_geometry(optarg, &opts->common) != 0) {
                exit(EXIT_FAILURE);
            }
            break;
        case 'd':
            if (bbx_cli_parse_dpi(optarg, &opts->common) != 0) {
                exit(EXIT_FAILURE);
            }
            break;
        case 'r': {
            unsigned int orientation;
            if (sscanf(optarg, "%u", &orientation) != 1 || orientation > 3) {
                bbx_log(BBX_LOG_LEVEL_ERROR, "Invalid orientation argument \"%s\"\n", optarg);
                exit(EXIT_FAILURE);
            }
            switch (orientation) {
                case 0:
                    opts->rotation = LV_DISPLAY_ROTATION_0;
                    break;
                case 1:
                    opts->rotation = LV_DISPLAY_ROTATION_270;
                    break;
                case 2:
                    opts->rotation = LV_DISPLAY_ROTATION_180;
                    break;
                case 3:
                    opts->rotation = LV_DISPLAY_ROTATION_90;
                    break;
            }
            break;
        }
        case 'h':
            print_usage();
            exit(EXIT_SUCCESS);
        case 'v':
            opts->common.verbose = true;
            break;
        case 'V':
            bbx_cli_print_version_and_exit("f0rmz");
            break;
        default:
            print_usage();
            exit(EXIT_FAILURE);
        }
    }
}
