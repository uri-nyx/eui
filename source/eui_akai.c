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
 * EUI_SDL3.C
 *
 */

#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "eui_akai.h"

/*
 *
 * state
 *
 */

static int scancode_table_initialized = EUI_FALSE;
static int scancode_table[AKAI_MAX_SCANCODE];

/*
 *
 * private functions
 *
 */

static void initialize_scancode_table(void)
{
    if (scancode_table_initialized) return;

    scancode_table[KEY_ESCAPE]        = EUI_SCANCODE_ESCAPE;
    scancode_table[KEY_ONE]           = EUI_SCANCODE_1;
    scancode_table[KEY_TWO]           = EUI_SCANCODE_2;
    scancode_table[KEY_THREE]         = EUI_SCANCODE_3;
    scancode_table[KEY_FOUR]          = EUI_SCANCODE_4;
    scancode_table[KEY_FIVE]          = EUI_SCANCODE_5;
    scancode_table[KEY_SIX]           = EUI_SCANCODE_6;
    scancode_table[KEY_SEVEN]         = EUI_SCANCODE_7;
    scancode_table[KEY_EIGHT]         = EUI_SCANCODE_8;
    scancode_table[KEY_NINE]          = EUI_SCANCODE_9;
    scancode_table[KEY_NULL]          = EUI_SCANCODE_0;
    scancode_table[KEY_MINUS]         = EUI_SCANCODE_MINUS;
    scancode_table[KEY_EQUAL]         = EUI_SCANCODE_EQUALS;
    scancode_table[KEY_BACKSPACE]     = EUI_SCANCODE_BACKSPACE;
    scancode_table[KEY_TAB]           = EUI_SCANCODE_TAB;
    scancode_table[KEY_Q]             = EUI_SCANCODE_Q;
    scancode_table[KEY_W]             = EUI_SCANCODE_W;
    scancode_table[KEY_E]             = EUI_SCANCODE_E;
    scancode_table[KEY_R]             = EUI_SCANCODE_R;
    scancode_table[KEY_T]             = EUI_SCANCODE_T;
    scancode_table[KEY_Y]             = EUI_SCANCODE_Y;
    scancode_table[KEY_U]             = EUI_SCANCODE_U;
    scancode_table[KEY_I]             = EUI_SCANCODE_I;
    scancode_table[KEY_O]             = EUI_SCANCODE_O;
    scancode_table[KEY_P]             = EUI_SCANCODE_P;
    scancode_table[KEY_LEFT_BRACKET]  = EUI_SCANCODE_LEFTBRACKET;
    scancode_table[KEY_RIGHT_BRACKET] = EUI_SCANCODE_RIGHTBRACKET;
    scancode_table[KEY_ENTER]         = EUI_SCANCODE_ENTER;
    scancode_table[KEY_LEFT_CONTROL]  = EUI_SCANCODE_CONTROL;
    scancode_table[KEY_RIGHT_CONTROL] = EUI_SCANCODE_CONTROL;
    scancode_table[KEY_A]             = EUI_SCANCODE_A;
    scancode_table[KEY_S]             = EUI_SCANCODE_S;
    scancode_table[KEY_D]             = EUI_SCANCODE_D;
    scancode_table[KEY_F]             = EUI_SCANCODE_F;
    scancode_table[KEY_G]             = EUI_SCANCODE_G;
    scancode_table[KEY_H]             = EUI_SCANCODE_H;
    scancode_table[KEY_J]             = EUI_SCANCODE_J;
    scancode_table[KEY_K]             = EUI_SCANCODE_K;
    scancode_table[KEY_L]             = EUI_SCANCODE_L;
    scancode_table[KEY_SEMICOLON]     = EUI_SCANCODE_SEMICOLON;
    scancode_table[KEY_APOSTROPHE]    = EUI_SCANCODE_QUOTE;
    scancode_table[KEY_GRAVE]         = EUI_SCANCODE_TILDE;
    scancode_table[KEY_LEFT_SHIFT]    = EUI_SCANCODE_LSHIFT;
    scancode_table[KEY_BACKSLASH]     = EUI_SCANCODE_BACKSLASH;
    scancode_table[KEY_Z]             = EUI_SCANCODE_Z;
    scancode_table[KEY_X]             = EUI_SCANCODE_X;
    scancode_table[KEY_C]             = EUI_SCANCODE_C;
    scancode_table[KEY_V]             = EUI_SCANCODE_V;
    scancode_table[KEY_B]             = EUI_SCANCODE_B;
    scancode_table[KEY_N]             = EUI_SCANCODE_N;
    scancode_table[KEY_M]             = EUI_SCANCODE_M;
    scancode_table[KEY_COMMA]         = EUI_SCANCODE_COMMA;
    scancode_table[KEY_PERIOD]        = EUI_SCANCODE_PERIOD;
    scancode_table[KEY_SLASH]         = EUI_SCANCODE_SLASH;
    scancode_table[KEY_RIGHT_SHIFT]   = EUI_SCANCODE_RSHIFT;
    scancode_table[KEY_KP_MULTIPLY]   = EUI_SCANCODE_MULTIPLY;
    scancode_table[KEY_LEFT_ALT]      = EUI_SCANCODE_ALT;
    scancode_table[KEY_SPACE]         = EUI_SCANCODE_SPACE;
    scancode_table[KEY_CAPS_LOCK]     = EUI_SCANCODE_CAPSLOCK;
    scancode_table[KEY_F1]            = EUI_SCANCODE_F1;
    scancode_table[KEY_F2]            = EUI_SCANCODE_F2;
    scancode_table[KEY_F3]            = EUI_SCANCODE_F3;
    scancode_table[KEY_F4]            = EUI_SCANCODE_F4;
    scancode_table[KEY_F5]            = EUI_SCANCODE_F5;
    scancode_table[KEY_F6]            = EUI_SCANCODE_F6;
    scancode_table[KEY_F7]            = EUI_SCANCODE_F7;
    scancode_table[KEY_F8]            = EUI_SCANCODE_F8;
    scancode_table[KEY_F9]            = EUI_SCANCODE_F9;
    scancode_table[KEY_F10]           = EUI_SCANCODE_F10;
    scancode_table[KEY_NUM_LOCK]      = EUI_SCANCODE_NUMLOCK;
    scancode_table[KEY_SCROLL_LOCK]   = EUI_SCANCODE_SCROLLLOCK;
    scancode_table[KEY_HOME]          = EUI_SCANCODE_HOME;
    scancode_table[KEY_UP]            = EUI_SCANCODE_UP;
    scancode_table[KEY_PAGE_UP]       = EUI_SCANCODE_PAGEUP;
    scancode_table[KEY_LEFT]          = EUI_SCANCODE_LEFT;
    scancode_table[KEY_RIGHT]         = EUI_SCANCODE_RIGHT;
    scancode_table[KEY_KP_ADD]        = EUI_SCANCODE_PLUS;
    scancode_table[KEY_END]           = EUI_SCANCODE_END;
    scancode_table[KEY_DOWN]          = EUI_SCANCODE_DOWN;
    scancode_table[KEY_PAGE_DOWN]     = EUI_SCANCODE_PAGEDOWN;
    scancode_table[KEY_INSERT]        = EUI_SCANCODE_INSERT;
    scancode_table[KEY_DELETE]        = EUI_SCANCODE_DELETE;
    scancode_table[KEY_F11]           = EUI_SCANCODE_F11;
    scancode_table[KEY_F12]           = EUI_SCANCODE_F12;

    scancode_table_initialized = EUI_TRUE;
}

/*
 *
 * public functions
 *
 */

/* process and push SDL_Event */
void eui_akai_event_push(unsigned long *event) // XXX
{
    eui_event_t eui_event;

    initialize_scancode_table();
    return;
}
