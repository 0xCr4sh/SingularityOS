#include <include/limine.h>
#include "limine.h"
#include "boot.h"

__attribute__((used, section(".limine_requests")))
static volatile LIMINE_BASE_REVISION(3)

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start_marker[4] = {
    0xf6b8f4b39de7d1ae,
    0xfab91a6940fcb9cf,
    0x785c6ed015d3e316,
    0x181e920a7852b9d9
};

__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST,
    .revision = 0,
    .response = 0
};

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[2] = {
    0xadc0e0531bb10d03,
    0x9572709f31764c62
};

static volatile struct limine_module_request font_request
__attribute__((used, section(".limine_requests"), aligned(8))) = {
    .id = LIMINE_MODULE_REQUEST,
    .revision = 0
};

int limine_framebuffer_init(volatile struct framebuffer* boot_fb)
{
    if (framebuffer_request.response == 0)
        return 0;

    struct limine_framebuffer_response *response =
        framebuffer_request.response;

    if (response->framebuffer_count == 0 ||
        response->framebuffers == 0 ||
        response->framebuffers[0] == 0)
        return 0;


    

    struct limine_framebuffer *fb = response->framebuffers[0];

    *boot_fb = (volatile struct framebuffer) {
        .address = fb->address,
        .width = fb->width,
        .height = fb->height,
        .pitch = fb->pitch,
        .bpp = fb->bpp,
    };

    return 1;
}


int limint_load_font(void** address, uint64_t* size)
{
    if (font_request.response == 0 || font_request.response->module_count == 0) {
        // Font module wasn't loaded.
        return 0;
    }

    struct limine_file *font_file = font_request.response->modules[0];

    const uint8_t *font_data = font_file->address;
    uint64_t font_size = font_file->size;

    *address = (void*)font_data;
    *size = font_size;

    return 1;
}