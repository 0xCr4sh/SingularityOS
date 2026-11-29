#include <stdarg.h>
#include <kernel/framebuffer/framebuffer.h>
#include <kernel/string/stringfuncs.h>
#include <kernel/memory/memory.h>
#include "text.h"
#include "console.h"

/* Parsed font loaded from the bootloader's font module. */
static struct font boot_font;

/* Cursor position in framebuffer pixel coordinates. */
static uint64_t cursor_x = 0;
static uint64_t cursor_y = 0;

/* Framebuffer dimensions in pixels. */
static uint64_t fb_width = 0;
static uint64_t fb_height = 0;

/* Default console colors: white text on a black background. */
static uint32_t foreground_color = 0x00FFFFFF;
static uint32_t background_color = 0x00000000;

/*
 * Initializes the console.
 *
 * Parses the font supplied by the bootloader and stores the
 * framebuffer dimensions for cursor positioning and scrolling.
 */
bool console_init(const struct boot_info *boot)
{
    int boot_font_status = font_init(
        &boot_font,
        boot->font.address,
        boot->font.size);

    /* The console cannot render text without a valid font. */
    if (!boot_font_status)
    {
        return 0;
    }

    fb_height = boot->framebuffer.height;
    fb_width = boot->framebuffer.width;

    return 1;
}

/*
 * Writes a single character to the console.
 *
 * Special characters update the cursor instead of being rendered.
 * Ordinary characters are drawn using the current font and colors.
 */
void console_putchar(char c)
{
    /* Reject calls made before font initialization. */
    if (!boot_font.data)
        return;

    /* Make room if the next character would exceed the screen bounds. */
    console_use_scroll();

    switch (c)
    {
    case '\n':
        /* Start a new line. */
        cursor_x = 0;
        cursor_y += boot_font.height;
        break;

    case '\r':
        /* Return to the beginning of the current line. */
        cursor_x = 0;
        break;

    case '\t':
        /* Advance by four character widths. */
        cursor_x += boot_font.width * 4;
        break;

    default:
        /* Draw the character and advance the cursor horizontally. */
        text_draw_char(
            &boot_font,
            (uint8_t)c,
            cursor_x,
            cursor_y,
            foreground_color,
            background_color);

        cursor_x += boot_font.width;
        break;
    }
}

/*
 * Writes a null-terminated string to the console.
 *
 * Special characters are interpreted rather than drawn as glyphs.
 * Ordinary characters are rendered using the current font and colors.
 */
void console_write(const char *str)
{
    if (!str || !boot_font.data)
        return;

    while (*str)
    {
        console_putchar(*str);
        str++;
    }
}

/*
 * Prints formatted output using a small subset of printf formatting.
 *
 * Each supported format specifier retrieves its corresponding
 * argument and forwards the result to the appropriate console function.
 */
void console_printf(const char *format, ...)
{
    va_list args;
    va_start(args, format);

    for (const char *traverse = format; *traverse != '\0'; traverse++)
    {
        /* Print ordinary characters directly. */
        if (__builtin_expect(*traverse != '%', 1))
        {
            console_putchar(*traverse);
            continue;
        }

        /* Move to the character following '%'. */
        traverse++;

        /* Ignore a trailing '%' with no format specifier. */
        if (*traverse == '\0')
        {
            console_putchar('%');
            break;
        }

        /* Helper macro to cut down repetitive boilerplate for printing integers */
        #define PRINT_NUM(type, is_signed, base) do { \
            type num = va_arg(args, type); \
            char buffer[32]; \
            if (is_signed) int64_to_string((int64_t)num, buffer, base); \
            else uint64_to_string((uint64_t)num, buffer, base); \
            console_rawprint(buffer); \
        } while(0)

        switch (*traverse)
        {
        case 'd':
            PRINT_NUM(int, true, 10);
            break;

        case 'u':
            PRINT_NUM(unsigned int, false, 10);
            break;

        case 'o':
            PRINT_NUM(unsigned int, false, 8);
            break;

        case 'x':
            PRINT_NUM(unsigned int, false, 16);
            break;

        case 'p':
            {
                /* 
                 * Support for %p pointer printing.
                 * Fetches the void* pointer value, casts it, prints a 0x prefix,
                 * and outputs the hex address using the unified macro.
                 */
                void *ptr = va_arg(args, void *);
                console_rawprint("0x");
                
                char buffer[32];
                uint64_to_string((uint64_t)(uintptr_t)ptr, buffer, 16);
                console_rawprint(buffer);
                break;
            }

        case 'l':
            traverse++; /* Consume the first 'l' to see what follows */
            
            if (*traverse == 'l')
            {
                traverse++; /* Consume the second 'l' */
                if (*traverse == 'd')
                {
                    PRINT_NUM(long long int, true, 10); /* Support for %lld */
                }
                else if (*traverse == 'u')
                {
                    PRINT_NUM(unsigned long long int, false, 10); /* Support for %llu */
                }
                else if (*traverse == 'o')
                {
                    PRINT_NUM(unsigned long long int, false, 8);
                }
                else if (*traverse == 'x')
                {
                    PRINT_NUM(unsigned long long int, false, 16);
                }
                else if (*traverse == '\0')
                {
                    traverse--;
                    break;
                }
                else
                {
                    /* Unsupported character following '%ll', print safely */
                    console_putchar('%');
                    console_putchar('l');
                    console_putchar('l');
                    console_putchar(*traverse);
                }
            }
            else if (*traverse == 'd')
            {
                PRINT_NUM(long int, true, 10); /* Support for %ld */
            }
            else if (*traverse == 'u')
            {
                PRINT_NUM(unsigned long int, false, 10); /* Support for %lu */
            }
            else if (*traverse == 'o')
            {
                PRINT_NUM(unsigned long int, false, 8);
            }
            else if (*traverse == 'x')
            {
                PRINT_NUM(unsigned long int, false, 16);
            }
            else if (*traverse == '\0')
            {
                /* Handle edge case where format ends abruptly with '%l' */
                traverse--;
                break;
            }
            else
            {
                /* Unsupported character following '%l', print safely */
                console_putchar('%');
                console_putchar('l');
                console_putchar(*traverse);
            }
            break;

        case 'c':
            /* Variadic char arguments are promoted to int. */
            console_putchar((uint8_t)va_arg(args, int));
            break;

        case 's':
            {
                /* Replace a null string pointer with a readable fallback. */
                const char *str = va_arg(args, const char *);
                console_write(str ? str : "(null)");
                break;
            }

        case '%':
            /* Print a literal percent sign. */
            console_putchar('%');
            break;

        default:
            /* Preserve unsupported format sequences. */
            console_putchar('%');
            console_putchar(*traverse);
            break;
        }
        
        #undef PRINT_NUM
    }

    va_end(args);
}

/*
 * Clears the entire framebuffer and resets the cursor.
 *
 * The next character will be printed at the top-left corner.
 */
void console_clear(void)
{
    framebuffer_clear(0x00);
    cursor_x = 0;
    cursor_y = 0;
}

/*
 * Changes the colors used for subsequent text rendering.
 */
void console_setcolor(uint32_t foreground, uint32_t background)
{
    foreground_color = foreground;
    background_color = background;
}

/*
 * Prints a string literally, one character at a time.
 *
 * Unlike console_write(), this function does not interpret special
 * characters. It is useful for output that has already been formatted,
 * such as the string representation of an integer.
 */
void console_rawprint(char *str)
{
    if (!str || !boot_font.data)
        return;

    while (*str)
    {
        /* Ensure the next glyph fits before drawing it. */
        console_use_scroll();

        text_draw_char(
            &boot_font,
            (uint8_t)*str,
            cursor_x,
            cursor_y,
            foreground_color,
            background_color);

        cursor_x += boot_font.width;
        str++;
    }
}


/*
 * Keeps the cursor within the framebuffer by wrapping and scrolling.
 *
 * Horizontal wrapping:
 *   If another character would exceed the framebuffer width, move
 *   the cursor to the beginning of the next text line.
 *
 * Vertical scrolling:
 *   If another text row would exceed the framebuffer height, move
 *   the existing framebuffer contents upward by one font height.
 *   Then clear the bottom rows so new text can be drawn there.
 *
 * The framebuffer pitch is measured in bytes per row, so it is used
 * to calculate memory offsets and the number of bytes to move or clear.
 */
void console_use_scroll(void)
{
    /* Wrap to the next text line if another glyph will not fit. */
    if (cursor_x + boot_font.width > fb_width)
    {
        cursor_x = 0;
        cursor_y += boot_font.height;
    }

    /* Scroll if the next complete glyph would extend beyond the screen. */
    if (cursor_y + boot_font.height > fb_height)
    {
        /*
         * Move everything upward by one text row.
         *
         * memmove() is required because the source and destination
         * memory ranges overlap.
         */
        memmove(
            (void *)get_framebuffer_address(),
            (void *)(get_framebuffer_address() + get_framebuffer_pitch() * boot_font.height),
            get_framebuffer_pitch() * (fb_height - boot_font.height));

        /*
         * Clear the bottom text row.
         *
         * The pitch converts the row position into a byte offset.
         * Clearing with zero produces black for a zero-valued pixel
         * representation in this framebuffer.
         */
        memset(
            (void *)(get_framebuffer_address() + get_framebuffer_pitch() * (fb_height - boot_font.height)),
            0x00,
            get_framebuffer_pitch() * boot_font.height);

        /* Keep the cursor at the corresponding position after scrolling. */
        cursor_y -= boot_font.height;
    }
}