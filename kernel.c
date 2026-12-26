
#include <stdint.h>
#include "limine.h"

/* NOVA OS - Limine boot requests */

__attribute__((used, section(".limine_requests")))
static volatile LIMINE_BASE_REVISION(3)

__attribute__((used, section(".limine_requests_start")))
static volatile LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests")))
static volatile struct limine_bootloader_info_request bootloader_info_request = {
    .id = LIMINE_BOOTLOADER_INFO_REQUEST,
    .revision = 0,
    .response = 0
};

__attribute__((used, section(".limine_requests_end")))
static volatile LIMINE_REQUESTS_END_MARKER;

/* Serial output */

static inline void outb(uint16_t port, uint8_t value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static void serial_init(void) {
    outb(0x3F9, 0x00);
    outb(0x3FB, 0x80);
    outb(0x3F8, 0x03);
    outb(0x3F9, 0x00);
    outb(0x3FB, 0x03);
    outb(0x3FA, 0xC7);
    outb(0x3FC, 0x0B);
}

static void serial_write(const char *s) {
    if (s == 0) return;

    while (*s) {
        outb(0x3F8, (uint8_t)*s++);
    }
}

/* NOVA OS kernel entry */

void _start(void) {
    serial_init();

    serial_write("\r\n");
    serial_write("================================\r\n");
    serial_write("          NOVA OS\r\n");
    serial_write("================================\r\n");
    serial_write("Kernel started successfully.\r\n");

    if (!LIMINE_BASE_REVISION_SUPPORTED) {
        serial_write("ERROR: Unsupported Limine revision.\r\n");
        for (;;) {
            __asm__ volatile ("hlt");
        }
    }

    serial_write("Limine base revision: OK\r\n");

    if (bootloader_info_request.response != 0) {
        serial_write("Bootloader: ");
        serial_write(bootloader_info_request.response->name);
        serial_write("\r\nVersion: ");
        serial_write(bootloader_info_request.response->version);
        serial_write("\r\n");
    } else {
        serial_write("Bootloader information unavailable.\r\n");
    }

    serial_write("NOVA OS initialization complete.\r\n");

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
