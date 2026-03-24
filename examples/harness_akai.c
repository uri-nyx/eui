/*
MIT License

Copyright (c) 2026 uri-nyx

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

/*
 *
 * HARNESS_AKAI.C
 *
 */

#include <akai.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "eui.h"

#define EXAMPLE_FUNC example_order
#include "examples.h"

unsigned long screen[80*30];

/* main */
int main(int argc, char **argv)
{
    u8          oimode;
    u8          imode;
    bool        quit = false;
    sglSurface *surf;

    EUI_UNUSED(argc);
    EUI_UNUSED(argv);

    if (ak_dev_claim(DEV_FRAMEBUFFER) != A_OK) return 1;
    if (ak_dev_claim(DEV_TEXTBUFFER) != A_OK) return 1;
    if (ak_dev_claim(DEV_KEYBOARD) != A_OK) return 1;
    ak_dev_ctl(DEV_TEXTBUFFER, VCTL_MAP_FRAMEBUFFER, NULL, 0);
    ak_dev_ctl(DEV_TEXTBUFFER, TCTL_MAP_TEXTBUFFER, NULL, 0);
    oimode = ak_dev_ctl(PDEV_STDIN, PX_GETCANON, NULL, 0);
    imode  = oimode & ~IN_ECHO;
    ak_dev_ctl(PDEV_STDIN, PX_SETCANON, &imode, 1);

    fputs("\x1b[8m\x1b[2J\x1b[H\x1b[?25l\n", stdout);
    if (!sgl_init()) {
        fprintf(stderr, "Could not initialize gl context\n");
        goto end;
    }

    /* init eui */
    sgl_init();
    eui_init(640, 480, 8, 640, (void *)AKAI_FRAMEBUFFER);

    /* main loop */
    while (!quit) {
        /* update */
        i32 c;

        sgl_wait_vblank();

        c = (u16)(ak_dev_ctl(DEV_KEYBOARD, KCTL_GETKEY, NULL, 0) & ~0x8000U);
        bx1 += c == KEY_LEFT ? -1 : c == KEY_RIGHT ? 1 : 0;
        by1 += c == KEY_UP ? -10 : c == KEY_DOWN ? 10 : 0;

        quit = c == KEY_Q;

        sgl_begin_frame();
        // /* run eui context */
        if (eui_context_begin()) {
            /* run example func */
            EXAMPLE_FUNC();
            /* end eui context */
            eui_context_end();
        }
        sgl_end_frame();

        //memcpy((u32*)AKAI_TEXTBUFFER, screen, sizeof(screen));
    }

    /* quit */
    eui_quit();
    sgl_deinit();
end:
    /* reset video mode */
    fputs("\x1b[0m\x1b[2J\x1b[H\x1b[?25h", stdout);
    ak_dev_ctl(PDEV_STDIN, PX_SETCANON, &oimode, 1);

    return 0;
}
