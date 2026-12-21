/*
 *                 ___________________  _______________ ___
 *                 \__    ___/\_____  \ \_   _____/    |   \
 *                   |    |    /   |   \ |    __) |    |   /
 *                   |    |   /    |    \|     \  |    |  /
 *                   |____|   \_______  /\___  /  |______/
 *                                    \/     \/
 *         ___________ _______    ________.___ _______  ___________
 *         \_   _____/ \      \  /  _____/|   |\      \ \_   _____/
 *          |    __)_  /   |   \/   \  ___|   |/   |   \ |    __)_
 *          |        \/    |    \    \_\  \   /    |    \|        \
 *         /_______  /\____|__  /\______  /___\____|__  /_______  /
 *                 \/         \/        \/            \/        \
 *
 * MIT License
 * 
 * Copyright (c) 2019-2026 Marco Lizza
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include "log.h"

#include <core/platform.h>

#include <stdarg.h>
#include <string.h>

#if defined(DEBUG)
    #define _LOG_LEVEL LOG_LEVELS_ALL
#else   /* defined(DEBUG) */
    #define _LOG_LEVEL LOG_LEVELS_ERROR
#endif  /* defined(DEBUG) */

#if PLATFORM_ID == PLATFORM_LINUX
    #define _USE_COLORS
#endif

// http://jafrog.com/2013/11/23/colors-in-terminal.html
#if defined(_USE_COLORS)
    #define COLOR_BLACK      "\x1b[30m"
    #define COLOR_RED        "\x1b[31m"
    #define COLOR_GREEN      "\x1b[32m"
    #define COLOR_YELLOW     "\x1b[33m"
    #define COLOR_BLUE       "\x1b[34m"
    #define COLOR_MAGENTA    "\x1b[35m"
    #define COLOR_CYAN       "\x1b[36m"
    #define COLOR_WHITE      "\x1b[37m"

    #define COLOR_BLACK_HC   "\x1b[90m"
    #define COLOR_RED_HC     "\x1b[91m"
    #define COLOR_GREEN_HC   "\x1b[92m"
    #define COLOR_YELLOW_HC  "\x1b[93m"
    #define COLOR_BLUE_HC    "\x1b[94m"
    #define COLOR_MAGENTA_HC "\x1b[95m"
    #define COLOR_CYAN_HC    "\x1b[96m"
    #define COLOR_WHITE_HC   "\x1b[97m"

    #define COLOR_OFF        "\x1b[0m"
#endif  /* defined(_USE_COLORS) */

#if defined(_USE_COLORS)
static const char *_colors[Log_Levels_t_CountOf] = {
    COLOR_WHITE, COLOR_BLUE_HC, COLOR_CYAN, COLOR_GREEN, COLOR_YELLOW, COLOR_RED, COLOR_MAGENTA, COLOR_WHITE
};
#endif  /* defined(_USE_COLORS) */

static const char _prefixes[Log_Levels_t_CountOf] = {
    'A', 'T', 'D', 'I', 'W', 'E', 'F', 'N'
};

static Log_Levels_t _level;
static FILE *_stream;

static void _write(Log_Levels_t level, const char *tag, const char *text, va_list args)
{
    if (level < _level) {
        return;
    }

    if (!_stream) {
        return;
    }

#if defined(_USE_COLORS)
    fprintf(_stream, "%s[%c/%s]%s %s", COLOR_WHITE, _prefixes[level], tag, COLOR_OFF, _colors[level]);
#else   /* defined(_USE_COLORS) */
    fprintf(_stream, "[%c/%s] ", _prefixes[level], tag);
#endif  /* defined(_USE_COLORS) */
    vfprintf(_stream, text, args);
#if defined(_USE_COLORS)
    fputs(COLOR_OFF, _stream);
#endif  /* defined(_USE_COLORS) */
    if (text[strlen(text) - 1] != '\n') {
        fputs("\n", _stream);
    }
}

extern void Log_initialize(void)
{
    _level = LOG_LEVELS_NONE;
    _stream = stderr;
}

extern void Log_configure(bool enabled, FILE *stream)
{
    _level = enabled ? _LOG_LEVEL : LOG_LEVELS_NONE;
    _stream = stream ? _stream : stderr;
}

void Log_write(Log_Levels_t level, const char *tag, const char *text, ...)
{
    va_list args;
    va_start(args, text);
    _write(level, tag, text, args);
    va_end(args);
}

void Log_write_if(bool condition, Log_Levels_t level, const char *tag, const char *text, ...)
{
    if (!condition) {
        return;
    }
    va_list args;
    va_start(args, text);
    _write(level, tag, text, args);
    va_end(args);
}
