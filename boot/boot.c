#include "boot.h"
#include "limine.h"

int init_boot_info(struct boot_info* bi)
{
    if (!limine_framebuffer_init(&bi->framebuffer))
    {
        return 0;
    }

    if (!limint_load_font(&bi->font.address, &bi->font.size))
    {
        return 0;
    }

    return 1;
}