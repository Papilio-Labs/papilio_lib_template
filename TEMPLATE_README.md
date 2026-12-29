# Papilio Library Template

This is a template for creating new Papilio libraries that follow the Papilio Library Standards.

## Using This Template

### 1. Copy the template

Copy the folder to a new library name (any shell; shown with `cp`):

```bash
cp -r papilio_lib_template papilio_your_library_name
cd papilio_your_library_name
rm -rf .git          # start a fresh repository
```

### 2. Rename files and replace placeholders

One cross-platform Python script (no tools to install) renames the files and replaces the
placeholders. Edit the three names at the top and run it from inside the new folder:

```python
import pathlib
CLASS, SNAKE, SHORT = "PapilioRgbLed", "papilio_rgb_led", "rgbled"   # PascalCase, snake_case, CLI prefix
UPPER = SNAKE.upper()
pairs = [("PapilioTemplate", CLASS), ("PAPILIO_TEMPLATE", UPPER), ("papilio_lib_template", SNAKE),
         ("papilio_template", SNAKE), ("Template", CLASS[len("Papilio"):])]
for path in sorted(pathlib.Path(".").rglob("*"), key=lambda p: -len(p.parts)):
    if ".git" in path.parts or path.name == "LICENSE":
        continue
    if path.is_file() and path.suffix in {".h", ".cpp", ".ino", ".v", ".md", ".json", ".cst", ".py", ".ini"}:
        text = path.read_text(encoding="utf-8")
        for old, new in pairs:
            text = text.replace(old, new)
        text = text.replace('"template"', f'"{SHORT}"').replace("template ", f"{SHORT} ")
        path.write_text(text, encoding="utf-8")
    new_name = path.name
    for old, new in pairs:
        new_name = new_name.replace(old, new)
    if new_name != path.name:
        path.rename(path.with_name(new_name))
```

Review the result: the generic words "template" in prose and `TODO` markers need your own text.
The `TODO` markers are deliberate; search for them (`grep -rn TODO .`) and fill them in.

### 3. Wire it into a project

See the slot workflow at the end of this section. The template's module, class and example
already use slot 1 (`PapilioTemplate::fromSlot(1)`, base address `0x0100`).

### 4. Customize Each File

Review and customize:

- **library.json** - Update name, description, keywords, version, and **papilio metadata section**
  - Update gateware module information (file, parameters, description)
  - Specify Wishbone characteristics (address range, data width, burst support)
  - Document ESP32 class information
  - List CLI commands
- **README.md** - Document your library's purpose and API
- **AI_SKILL.md** - Add register maps and library-specific instructions
- **src/PapilioTemplate.h** - Define your public API
- **src/PapilioTemplate.cpp** - Implement your API
- **src/PapilioTemplateOS.h** - Define CLI commands (if applicable)
- **src/PapilioTemplateOS.cpp** - Implement CLI commands and tutorial
- **gateware/papilio_template.v** - Implement your Wishbone module
- **gateware/constraints/*.cst** - Define pin assignments for each board
- **gateware/README.md** - Document register map and hardware interface
- **tests/sim/*.v** - Write testbenches for your module
- **examples/TemplateCLI/TemplateCLI.ino** - Create example sketch

### 5. Add board support

For each Papilio board you support:

1. Create a constraint file in `gateware/constraints/<board_name>.cst`
2. Define all external pins used by your module
3. Include comments explaining each pin
4. Update README.md to list supported boards

Standard board name:
- `papilio_retrocade.cst` - Papilio RetroCade board

### 6. Update Papilio Metadata in library.json

The `papilio` section enables automatic library integration. Update these fields:

**Gateware:**
- `file` - Path to your Verilog module
- `module` - Module name as it appears in Verilog
- `parameters` - All configurable parameters with defaults
- `description` - Clear explanation of module purpose

**Wishbone:**
- `address_range` - How much address space your module needs (e.g., "32 bytes for 8 registers")
- `data_width` - Your data bus width (8, 16, 24, or 32)
- `burst_support` - `true` if you support burst transfers
- `features` - Array of supported operations

**ESP32:**
- `class` - Your C++ class name
- `headers` - Array of header files users need to include
- `init_params` - Parameters users pass to constructor
- `description` - Brief description of firmware API

**CLI:**
- `commands` - List all CLI commands with brief descriptions
- Update with your actual command list

This metadata enables:
- Automatic gateware discovery and inclusion in builds
- Board-specific constraint file selection
- Integration with future tooling and documentation generators

### 7. Test Your Library

```bash
# Run simulation tests
cd tests/sim
python run_all_sims.py

# Run hardware tests (if applicable)
cd tests/hw
pio test

# Test example sketch
cd examples/TemplateCLI
pio run
```

### 8. Remove this file

After completing customization, delete `TEMPLATE_README.md` from your library.

## Wiring a new library into a project (slot workflow)

There is no generator: you wire a library by hand in three places. The numbers must agree.

1. **Pick a slot.** Slot n of the Papilio bus lives at `n * 0x100` (slot 1 = `0x0100`, slot 2 = `0x0200`, ...).
   Slot 0 is reserved. Larger memories use the extended tier (`0x2000` and up, `EXT_CONNECT`).
2. **FPGA `top.v`.** Include `pwb_bus_wires.vh`, then connect the module to the slot:

   ```verilog
   `SLOT_CONNECT(1, papilio_template, my_template),
       .some_pin(some_pin)        // your external ports; the macro supplies clk, rst and the Wishbone port
   );
   ```

   Add the module's constraint file (`gateware/constraints/papilio_retrocade.cst`) to the project.
3. **ESP32 sketch.** Use the same slot number:

   ```cpp
   PapilioTemplate device = PapilioTemplate::fromSlot(1);   // base address 0x0100
   ```

   Initialise the bus first (`wishboneInit`) on the RetroCade SPI pins GPIO 1-4 (CLK 1, MOSI 2, CS 3, MISO 4).
   Never use GPIO 10-13: GPIO12 couples into the reset line on GPIO13.

The module decodes only the low address byte, so it works in any slot.

## Directory Structure

```
papilio_your_library/
├── library.json                     # PlatformIO metadata
├── README.md                        # Library documentation
├── AI_SKILL.md                      # AI assistant instructions
├── src/                             # ESP32 firmware
│   ├── PapilioYourLibrary.h         # Main API header
│   ├── PapilioYourLibrary.cpp       # Main API implementation
│   ├── PapilioYourLibraryOS.h       # OS plugin (optional)
│   └── PapilioYourLibraryOS.cpp     # OS plugin implementation
├── gateware/                        # FPGA modules
│   ├── README.md                    # Hardware documentation
│   ├── papilio_your_library.v       # Main Verilog module
│   └── constraints/                 # Pin definitions
│       └── papilio_retrocade.cst    # RetroCade pins
├── tests/                           # Test infrastructure
│   ├── sim/                         # Simulation tests
│   │   ├── README.md
│   │   ├── tb_your_library.v
│   │   └── run_all_sims.py
│   └── hw/                          # Hardware tests
│       ├── README.md
│       └── platformio.ini
├── run_all_tests.py                 # Top-level test runner
└── examples/
    └── YourLibraryCLI/
        └── YourLibraryCLI.ino       # Example sketch
```

## Standards Compliance

This template follows the Papilio Library Standards defined in:
- OpenSpec: `openspec/specs/papilio-library-standards/`
- Documentation: See project `AGENTS.md` → "Papilio Library Standards" section

## Need Help?

- Review reference implementations: `papilio_wb_register`, `papilio_wishbone_bus`
- Check `papilio_dev_tools` for testing infrastructure patterns
- See `papilio_dev_tools/AI_SKILL.md` for development guidance
