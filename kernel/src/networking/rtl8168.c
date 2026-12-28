#include <stdint.h>
#include <logging/print.h>
#include <pci.h>

// Find the RTL8168 and inspect its PCI configuration space. Returns 0 on success.
uint8_t rtl8168_init(void) {
    for (uint16_t bus = 0; bus < 256; bus++) {
        for (uint8_t device = 0; device < 32; device++) {
            if (pci_check_vendor((uint8_t)bus, device, 0) == PCI_VENDOR_NONE) {
                continue;
            }

            uint8_t header_type =
                pci_get_header_type((uint8_t)bus, device, 0);
            uint8_t function_count =
                (header_type & PCI_HEADER_MULTIFUNCTION) ? 8 : 1;

            for (uint8_t function = 0; function < function_count; function++) {
                if (pci_check_vendor((uint8_t)bus, device, function) != 0x10EC ||
                    pci_get_device_id((uint8_t)bus, device, function) != 0x8168) {
                    continue;
                }

                uint32_t id = pci_config_read_dword(
                    (uint8_t)bus, device, function, PCI_OFFSET_VENDOR_ID);
                uint32_t bar0 = pci_config_read_dword(
                    (uint8_t)bus, device, function, PCI_OFFSET_BAR0);
                uint32_t bar2 = pci_config_read_dword(
                    (uint8_t)bus, device, function, PCI_OFFSET_BAR2);

                print("rtl8168: %u:%u.%u id=0x%x BAR0=0x%x BAR2=0x%x\n",
                      bus, device, function, id, bar0, bar2);
                return 0;
            }
        }
    }

    print("rtl8168: PCI device 10ec:8168 not found\n");
    return 1;
}