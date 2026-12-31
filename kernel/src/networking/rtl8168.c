
#include <stdint.h>
#include <logging/print.h>
#include <pci.h>
#include <portio.h>
#include <mm/page.h>
#include <mm/hhdm.h>
#include <networking/rtl8168.h>

#define RTL8168_VENDOR_ID       0x10EC
#define RTL8168_DEVICE_ID       0x8168

#define PCI_CMD_MEM_SPACE       (1 << 1)
#define PCI_CMD_BUS_MASTER      (1 << 2)

#define RTL_REG_MAC0            0x00
#define RTL_REG_CHIPCMD         0x37
#define RTL_CMD_RESET           0x10

static bool rtl8168_find_device(uint8_t *out_bus, uint8_t *out_dev, uint8_t *out_func) {
    for (uint16_t bus = 0; bus < 256; bus++) {
        for (uint8_t dev = 0; dev < 32; dev++) {
            if (pci_check_vendor((uint8_t)bus, dev, 0) == PCI_VENDOR_NONE) {
                continue;
            }

            uint8_t header = pci_get_header_type((uint8_t)bus, dev, 0);
            uint8_t func_count = (header & PCI_HEADER_MULTIFUNCTION) ? 8 : 1;

            for (uint8_t func = 0; func < func_count; func++) {
                uint16_t vendor = pci_check_vendor((uint8_t)bus, dev, func);
                uint16_t device = pci_get_device_id((uint8_t)bus, dev, func);

                if (vendor == RTL8168_VENDOR_ID && device == RTL8168_DEVICE_ID) {
                    *out_bus = (uint8_t)bus;
                    *out_dev = dev;
                    *out_func = func;
                    return true;
                }
            }
        }
    }
    return false;
}

uint8_t rtl8168_init(void) {
    uint8_t bus, device, function;
    if (!rtl8168_find_device(&bus, &device, &function)) {
        print("rtl8168: PCI device 10ec:8168 not found\n");
        return 1;
    }

    uint32_t id   = pci_config_read_dword(bus, device, function, PCI_OFFSET_VENDOR_ID);
    uint32_t bar0 = pci_config_read_dword(bus, device, function, PCI_OFFSET_BAR0);
    uint32_t bar2 = pci_config_read_dword(bus, device, function, PCI_OFFSET_BAR2);
    uint32_t bar3 = pci_config_read_dword(bus, device, function, PCI_OFFSET_BAR3);

    print("rtl8168: %u:%u.%u id=0x%x BAR0=0x%x BAR2=0x%x BAR3=0x%x\n",
          bus, device, function, id, bar0, bar2, bar3);

    uint16_t cmd = pci_config_read_word(bus, device, function, PCI_OFFSET_COMMAND);
    cmd |= PCI_CMD_MEM_SPACE | PCI_CMD_BUS_MASTER;
    pci_config_write_word(bus, device, function, PCI_OFFSET_COMMAND, cmd);

    if ((bar2 & 0x1) != 0) {
        print("rtl8168: BAR2 is not MMIO\n");
        return 1;
    }

    uint64_t phys = bar2 & 0xFFFFFFF0ULL;
    if (((bar2 >> 1) & 0x3) == 0x2) {
        phys |= ((uint64_t)bar3 << 32);
    }

    void *virt = phys_to_virt(phys);
    paging_map_page(kernel_pml4, virt, phys,
                    PAGE_PRESENT | PAGE_WRITABLE | PAGE_WRITE_THROUGH | PAGE_DISABLE_CACHE);
    volatile uint8_t *mmio = (volatile uint8_t *)virt;

    mmio[RTL_REG_CHIPCMD] = RTL_CMD_RESET;

    uint32_t timeout = 100000;
    while ((mmio[RTL_REG_CHIPCMD] & RTL_CMD_RESET) && --timeout) {
        asm volatile("pause");
    }
    if (timeout == 0) {
        print("rtl8168: hardware reset timed out\n");
        return 1;
    }

    uint8_t mac[6];
    for (uint8_t i = 0; i < 6; i++) {
        mac[i] = mmio[RTL_REG_MAC0 + i];
    }

    print("rtl8168: initialized (MAC %02x:%02x:%02x:%02x:%02x:%02x)\n",
          mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

    return 0;
}
