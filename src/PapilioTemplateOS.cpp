#include "PapilioTemplateOS.h"

#ifdef ENABLE_PAPILIO_OS

// Singleton instance for static callbacks
PapilioTemplateOS* PapilioTemplateOS::_instance = nullptr;

PapilioTemplateOS::PapilioTemplateOS(PapilioTemplate* device)
    : _device(device) {
    _instance = this;
    registerCommands();
}

void PapilioTemplateOS::setDevice(PapilioTemplate* device) {
    _device = device;
}

void PapilioTemplateOS::registerCommands() {
    // Register all commands with the "template" module prefix.
    // Read-only commands never change hardware; argument specs are used by PapilioOS.execute()/describeJson().
    static const PapilioArgSpec writeArgs[] = {{"value", PAPILIO_ARG_INT, true, "Value, decimal or 0x hex"}};
    PapilioOS.registerCommand("template", "tutorial", handleTutorial,
                              "Interactive step-by-step tutorial");
    PapilioOS.registerCommand("template", "help", handleHelp,
                              "Show all available commands", nullptr, 0, true);
    PapilioOS.registerCommand("template", "status", handleStatus,
                              "Display device status", nullptr, 0, true);
    PapilioOS.registerCommand("template", "enable", handleEnable,
                              "Enable the device", nullptr, 0, false);
    PapilioOS.registerCommand("template", "disable", handleDisable,
                              "Disable the device", nullptr, 0, false);
    PapilioOS.registerCommand("template", "write", handleWrite,
                              "Write data to device: template write <value>", writeArgs, 1, false);
    PapilioOS.registerCommand("template", "read", handleRead,
                              "Read data from device", nullptr, 0, true);
    PapilioOS.registerCommand("template", "reset", handleReset,
                              "Reset the device", nullptr, 0, false);
}

// Command Handlers

void PapilioTemplateOS::handleTutorial(int argc, char** argv) {
    // Non-blocking: Papilio OS runs one step per Enter and keeps loop() going
    static const PapilioTutorialStep steps[] = {
        {"Check device status", "template status"},
        {"Enable the device", "template enable"},
        {"Write data to device", "template write 0x1234"},
        {"Read data from device", "template read"},
        {"Disable the device", "template disable"}
    };
    PapilioOS.startTutorial("PapilioTemplate tutorial", steps, sizeof(steps) / sizeof(steps[0]),
                            "Run 'template help' for the full command list.");
}

void PapilioTemplateOS::handleHelp(int argc, char** argv) {
    PapilioOS.out().println("\nPapilioTemplate Commands:");
    PapilioOS.out().println("  template tutorial       - Interactive step-by-step tutorial");
    PapilioOS.out().println("  template status         - Display device status");
    PapilioOS.out().println("  template enable         - Enable the device");
    PapilioOS.out().println("  template disable        - Disable the device");
    PapilioOS.out().println("  template write <value>  - Write data to device (hex or decimal)");
    PapilioOS.out().println("  template read           - Read data from device");
    PapilioOS.out().println("  template reset          - Reset the device");
    PapilioOS.out().println("\nFor detailed guidance, run: template tutorial");
}

void PapilioTemplateOS::handleStatus(int argc, char** argv) {
    if (!_instance || !_instance->_device) {
        PapilioOS.out().println("Error: Device not initialized");
        return;
    }

    uint8_t status = _instance->_device->getStatus();
    
    PapilioOS.out().println("\nDevice Status:");
    PapilioOS.out().printf("  Status Register: 0x%02X\n", status);
    PapilioOS.out().printf("  Ready: %s\n", (status & 0x01) ? "Yes" : "No");
    PapilioOS.out().printf("  Error: %s\n", (status & 0x02) ? "Yes" : "No");
    PapilioOS.out().printf("  Base Address: 0x%04X\n", _instance->_device->getBaseAddress());
}

void PapilioTemplateOS::handleEnable(int argc, char** argv) {
    if (!_instance || !_instance->_device) {
        PapilioOS.out().println("Error: Device not initialized");
        return;
    }

    _instance->_device->setEnable(true);
    PapilioOS.out().println("Device enabled");
}

void PapilioTemplateOS::handleDisable(int argc, char** argv) {
    if (!_instance || !_instance->_device) {
        PapilioOS.out().println("Error: Device not initialized");
        return;
    }

    _instance->_device->setEnable(false);
    PapilioOS.out().println("Device disabled");
}

void PapilioTemplateOS::handleWrite(int argc, char** argv) {
    if (!_instance || !_instance->_device) {
        PapilioOS.out().println("Error: Device not initialized");
        return;
    }

    if (argc < 2) {
        PapilioOS.out().println("Usage: template write <value>");
        PapilioOS.out().println("  value: decimal or hex (0x prefix)");
        return;
    }

    // Parse value (supports decimal and hex)
    uint32_t value;
    if (strncmp(argv[1], "0x", 2) == 0 || strncmp(argv[1], "0X", 2) == 0) {
        value = strtoul(argv[1], nullptr, 16);
    } else {
        value = strtoul(argv[1], nullptr, 10);
    }

    _instance->_device->writeData(value);
    PapilioOS.out().printf("Wrote 0x%08X to device\n", value);
}

void PapilioTemplateOS::handleRead(int argc, char** argv) {
    if (!_instance || !_instance->_device) {
        PapilioOS.out().println("Error: Device not initialized");
        return;
    }

    uint32_t value = _instance->_device->readData();
    PapilioOS.out().printf("Read: 0x%08X (%u)\n", value, value);
}

void PapilioTemplateOS::handleReset(int argc, char** argv) {
    if (!_instance || !_instance->_device) {
        PapilioOS.out().println("Error: Device not initialized");
        return;
    }

    _instance->_device->reset();
    PapilioOS.out().println("Device reset");
}

#endif // ENABLE_PAPILIO_OS
