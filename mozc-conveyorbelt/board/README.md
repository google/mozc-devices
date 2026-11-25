# Board Assembly Guide

For the entire keyboard assembly, please refer to the [Build Guide](../buildguide.md).
Generic components and parts with LCSC reference links can be mounted during PCB manufacturing if assembly (PCBA) is requested at services such as JLCPCB.

This project adopts [kinema](https://github.com/toyoshim-i/kinema), a hardware description language (Verilog)-based PCB development toolchain, for board circuit design.
By generating netlists directly from structural Verilog circuit descriptions and syncing them into KiCad, circuit modifications and KiCad board layout work can be continuously connected, with complete equivalence between the layout and circuit definition automatically verified using `kinema check`. Installing `kinema` is not required if you are simply building with the provided data; if you want to modify or verify the circuits yourself, see [Notes](#notes) at the end of this guide.

## Bill of Materials (Electronic Parts)

### Board A (board_a)

Ref                                      | Description                             | Qty | Notes / Reference Links
:--------------------------------------- | :-------------------------------------- | :-: | :----------------------
C1, C4-C7                                | 0.1μF ceramic capacitor (0402)          | 5   | Factory PCBA
R1-R3, R6-R12, R14-R21, R23-R30, R32-R39 | 1kΩ resistor (0402)                     | 34  | Factory PCBA
R4, R13, R22, R31                        | 10kΩ resistor (0402)                    | 4   | Factory PCBA
U1, U3-U6                                | 8-bit shift register 74HC166 (TSSOP-16) | 5   | LCSC: [C546649](https://www.lcsc.com/product-detail/C546649.html) (Factory PCBA)
J1                                       | 2.54mm pitch 1x03 pin header / socket   | 1   | For Controller Board (DATA, SCLK, SL, manual soldering)
J2                                       | 2.54mm pitch 1x02 pin header / socket   | 1   | For Controller Board (BAT, GND, manual soldering)
J3                                       | 2.54mm pitch 1x01 pin header / socket   | 1   | For Power Board (GND, manual soldering)
J4                                       | 2.54mm pitch 1x01 pin header / socket   | 1   | For Power Board (VCC, manual soldering)
J5                                       | 2.54mm pitch 1x01 pin header / socket (optional) | (1) | For Power Board mechanical stability (NC / unconnected, manual soldering)

### Board B (board_b) x2

Ref                                         | Description                             | Qty | Notes / Reference Links
:------------------------------------------ | :-------------------------------------- | :-: | :----------------------
C8-C12                                      | 0.1μF ceramic capacitor (0402)          | 5   | Factory PCBA
R40, R49, R58, R67, R76                     | 10kΩ resistor (0402)                    | 5   | Factory PCBA
R41-R48, R50-R57, R59-R66, R68-R75, R77-R84 | 1kΩ resistor (0402)                     | 40  | Factory PCBA
U7-U11                                      | 8-bit shift register 74HC166 (TSSOP-16) | 5   | LCSC: [C546649](https://www.lcsc.com/product-detail/C546649.html) (Factory PCBA)

### Power Board (power)

Ref | Description                             | Qty | Notes / Reference Links
:-- | :-------------------------------------- | :-: | :----------------------
BT1 | CR1220 coin cell battery holder (SMD, CH291-1220LF) | 1   | Akizuki Denshi: [109561](https://akizukidenshi.com/catalog/g/g109561/) (Manual soldering / trim pad 1 lead tip slightly)
SW1 | SPDT slide switch (SMD, MSK-12C02)      | 1   | LCSC: [C431540](https://www.lcsc.com/product-detail/C431540.html) (Factory PCBA / power switch)
C1  | 10μF ceramic capacitor (0603/1608)      | 1   | Factory PCBA / power supply decoupling
J1  | 2.54mm pitch 1x01 pin header / socket   | 1   | For Board A connection (GND, manual soldering)
J2  | 2.54mm pitch 1x01 pin header / socket   | 1   | For Board A connection (VCC, manual soldering)
J3  | 2.54mm pitch 1x01 pin header / socket (optional) | (1) | Mechanical stability (NC / unconnected, manual soldering)

### Controller Board (nrf52840)

Ref | Description                             | Qty | Notes / Reference Links
:-- | :-------------------------------------- | :-: | :----------------------
U1  | Seeed Studio XIAO BLE nRF52840          | 1   | Akizuki Denshi: [117341](https://akizukidenshi.com/catalog/g/g117341/) (Manual soldering)
J1  | 2.54mm pitch 1x03 pin header / socket   | 1   | For Board A connection (DATA, SCLK, SL, manual soldering)
J2  | 2.54mm pitch 1x02 pin header / socket   | 1   | For Board A connection (BAT, GND, manual soldering)
C1  | 10μF ceramic capacitor (0603/1608)      | 1   | Factory PCBA (optional) / battery supply decoupling

### Backpanel PCB (backpanel)

None (no electronic components are mounted; the bare PCB is used on its own).

## How to build
### Configuration
![Configuration](../images/pcb_overview.webp)

The PCB for this keyboard is constructed by joining flexible PCB Board A with two Board Bs, and completed by attaching the Bluetooth controller board and the battery power board at the top-left corner.
The flexible PCBs connect by overlapping one column of cells at their respective edges.
Board A's red rightmost column overlaps with Board B's red leftmost column, and the same Board B's blue rightmost column overlaps with another Board B's blue leftmost column.
In this overview diagram, the upper side shows the exterior surface of the finished keyboard (the side where key switches are mounted), while the lower side shows the interior surface (the side where surface-mount components are mounted).

### Assembling the Power Board

Assembly of the power board is performed in four steps combining factory assembly (PCBA), manual soldering, and mechanical assembly.

#### Step 1: PCBA (Factory Assembly)
![Power Board Step 1 (PCBA)](../images/pcb_power_step1.webp)

1. **Factory Mounted Components (SW1, C1)**:
   - When using a PCBA service such as JLCPCB, have the surface-mount slide switch (SW1: MSK-12C02) and decoupling capacitor (C1: 10μF 0603) assembled at the factory.
   - The board will arrive with the tiny 0603 chip capacitor and side-actuated horizontal slide switch cleanly and reliably mounted.
2. **Empty Lands for Manual Assembly (DNP)**:
   - The battery holder (BT1) and pin headers (J1, J2, J3) are set as DNP (Do Not Populate), so their lands will arrive unpopulated.

#### Step 2: Soldering Coin Cell Battery Holder (BT1)
![Power Board Step 2 (Battery Holder)](../images/pcb_power_step2.webp)

1. **Trim Pad 1 (Positive Terminal) Lead**:
   - When mounted as-is, the tip of Pad 1 (the positive terminal on the right side of the board) of the coin cell battery holder (CH291-1220LF) slightly extends beyond the board outline. Trim approximately **0.6mm** off the lead tip with flush cutters before mounting.
2. **Soldering**:
   - Solder Pad 2 (negative terminal on the left side) and the trimmed Pad 1 (positive terminal on the right side) to their respective lands on the top surface.
   - **Caution**: Since pin headers will be inserted from the underside in the next step, be careful not to clog the surrounding through-holes (**J1, J2, J3**) with solder or component leads.

#### Step 3: Underside Pin Header Soldering
![Power Board Step 3 (Pin Headers)](../images/pcb_power_step3.webp)

1. **Insert Pin Headers**:
   - Flip the board over and insert three 2.54mm pitch 1x01 pin headers from the underside (B.Cu). Ensure the black plastic resin bases sit flush against the underside, with the long pin legs extending downwards (towards Board A).
   - **J1 (GND)**: System ground
   - **J2 (VCC)**: 3V power output
   - **J3 (NC)**: Unconnected (optional, provides 3-point mechanical stability with Board A)
2. **Solder on Top Surface**:
   - The short legs of the pin headers will protrude through the top-side (F.Cu) through-holes; solder them from the top surface.
3. **Remove Black Resin Bases**:
   - After soldering the pin headers, pull off the black plastic resin bases remaining on the underside using tweezers.
   - *Removing the resin bases allows the 3D-printed belt part (`Belt.stl`) to sit flush against the underside of the PCB in Step 4 with no gap.*

#### Step 4: Belt Link (Belt.stl) & Backpanel PCB Assembly
![Power Board Step 4 (Belt Link & Backpanel)](../images/pcb_power_step4.webp)

1. **Place the Belt Part (`stls/Belt.stl`)**:
   - Keep the power board flipped over (underside B.Cu facing up with the pins pointing upwards, as in Step 3), and place the flat side of the 3D-printed [`stls/Belt.stl`](../stls/Belt.stl) flush against the underside of the power board so that the three pins pass through the center opening of `Belt.stl`.
   - **Orientation Note**: Because `Belt.stl` has hinge joints on two opposite edges and flat sides on the other two edges, **be careful not to rotate it 90° off axis** (for the power board step alone, either 0° or 180° along the hinge axis is fine as long as the hinge axis is correct). Align it so the hinge joints are on the slide-switch (SW1) edge and the opposite edge, and check that the tabs of the backpanel PCB fit cleanly into the gaps between the hinge loops when stacked in the next step.
2. **Stack & Solder Backpanel PCB (`backpanel`)**:
   - Place the backpanel PCB (`backpanel`) over `Belt.stl`, aligning its holes with the three pins of the power board.
   - While sandwiching `Belt.stl` tightly between the power board and the backpanel PCB, solder each pin to its pad on the backpanel PCB to secure them together (leave the pin tips protruding from the backpanel intact for connecting to flexible Board A later).
3. **Battery Insertion & Verification**:
   - After all soldering is complete, insert a CR1220 coin cell into the holder with the positive side (marked surface) facing up.
   - Sliding the SW1 switch to ON will supply 3V output at the J2 (VCC) pin.

### Assembling the Controller Board
![Assembling Controller Board](../images/pcb_control_3d.webp)

1. **Mount Decoupling Capacitor (C1) (Optional)**:
   - Mounting C1 is optional. If factory PCBA was not requested and you choose to solder it manually, solder a 10μF ceramic capacitor (0603/1608 metric) to the pads in the center of the board's underside (you may omit it and proceed to the next step).
2. **Mount Pin Headers (J1, J2)**:
   - Insert J1 (1x03) and J2 (1x02) pin headers from the underside pointing downwards (towards Board A) and solder them from the top side.
   - After soldering, just as in Power Board Step 3, pull off the black plastic resin bases remaining on the underside using tweezers.
3. **Prepare Seeed XIAO BLE (U1) (Pin Headers & BAT+ Wire)**:
   - **Attach Pin Headers**: For the pin headers mounted on the XIAO BLE module, **omit the 1 end pin on the USB Type-C side (pins 1 and 14)** and use only 6 pins per row (pins 2–7 and 8–13; if using 7-pin headers, cut 1 pin off the end to make 6 pins). On the controller board as well, pins 1 and 14 have no through-holes (they are small top-side SMD pads that are unused in the circuit), and only pins 2 through 13 have through-holes.
   - **Pre-Solder BAT+ Wire (Important)**: Because the "+" pad (BAT+) on the underside of the XIAO BLE module becomes inaccessible once soldered onto the controller board, **always pre-solder a wire onto the XIAO BLE BAT+ pad before mounting the module onto the controller board**. To make alignment with the board hole easier, we **recommend using flexible wiring material (such as thin insulated lead wire) rather than a rigid metal pin**.

   ![Seeed XIAO BLE pin headers (end pin on USB-C side unused) & BAT+ wire](../images/pcb_control_xiao_pins.webp)
4. **Mount Seeed XIAO BLE (U1) onto the Controller Board**:
   - Place the XIAO BLE module onto the top surface of the controller board while guiding the wire pre-soldered to the BAT+ pad down through the dedicated through-hole (1.6mm diameter) on the controller board.
   - From the underside of the controller board, solder all 6 pins per row (12 pins total) of the XIAO BLE and the BAT+ wire passed through the hole, then flush-cut any protruding pin tails or excess wire underneath so they do not interfere when stacking `Belt.stl` and the backpanel PCB in the next step.
5. **Belt Link (`stls/Belt.stl`) & Backpanel PCB Assembly**:
   - Just as in Power Board Step 4, place the flat face of [`stls/Belt.stl`](../stls/Belt.stl) flush against the underside of the controller board, then place the backpanel PCB (`backpanel`) over it aligning the holes for J1 (3 pins) and J2 (2 pins).
   - **Orientation Warning (Important)**: Unlike the power board, the controller board's `Belt.stl` orientation must allow it to link cleanly with the power board's `Belt.stl`, so there is **only ONE correct direction**. Before soldering, always test-link the module with the assembled power board via their `Belt.stl` hinges and verify that **the controller board's USB Type-C connector overhangs above the power board's slide switch (SW1)**, matching the side view photo below.
   - Once you have verified the orientation, solder all five pins to the pads on the backpanel PCB while sandwiching `Belt.stl` tightly between the controller board and the backpanel PCB (leave the pin tips protruding from the backpanel intact for connecting to flexible Board A).

   ![Controller board assembly with Belt.stl and backpanel PCB](../images/pcb_control_belt.webp)

#### Completed Power & Controller Modules

Below are photos of the completed power board and controller board linked together via `Belt.stl` and their backpanel PCBs (left: Power Board, right: Controller Board). As shown in the side view, the assembly orientation is correct when the controller board's USB Type-C connector overhangs above the power board's slide switch (SW1).

| Side View | Underside (Backpanel Side) |
| :---: | :---: |
| ![Side view of Power & Controller modules](../images/pcb_modules_side.webp) | ![Underside view of Power & Controller modules](../images/pcb_modules_bottom.webp) |

The pins protruding from the backpanel side of these two modules (3 pins on the Power Board, 5 pins on the Controller Board) will be inserted into and soldered onto flexible PCB Board A in the next section.

### Connecting Flexible PCBs

#### Step 1: Connecting Power & Controller Modules to Flexible Board A
![Connecting Power & Controller modules to Flexible Board A](../images/pcb_flex_modules.webp)

Insert the pins protruding from the linked Power & Controller board pair (joined via `Belt.stl`) into their corresponding through-holes on flexible Board A and solder them.

> [!IMPORTANT]
> **Do not push the flexible PCB flush against the backpanel PCB; elevate it to the height of the `Belt.stl` hinge joints (the rotation axis) before soldering.**
>
> When the conveyor belt rotates and flexes, if the flexible PCB sits away from the height of the hinge axis, the flexible PCB itself would have to stretch or compress, preventing it from bending around the joints. As shown in the photo, leaving a gap above the backpanel PCB so that the flexible PCB aligns with the rotation axis height is critical.

- **Mounting Key Switches & `Belt.stl` to the Remaining Cells**:
  - Similarly attach [`stls/Belt.stl`](../stls/Belt.stl) and key switches to the remaining cells and solder them to the flexible PCBs.
  - Likewise, do not push the flexible PCB flush against the switch housings; solder them **spaced out as far toward the very tips of the switch pins as possible**. Although switch pins are not long enough to reach the exact center height of the rotation axis, keeping them near the pin tips provides enough clearance for the flexible PCB to bend smoothly when rotating.

#### Step 2: Joining Flexible PCBs Together
![Connecting Flexible PCBs](../images/pcb_overwrap.webp)

Unlike the overview diagram, the boards are flipped over for this assembly step.
That is, Board A is placed on the left, and Board B is placed overlapping it by one column on top to the right.
Because the switches will be soldered through the red-boxed overlapping column, make sure the switch holes are aligned precisely.

In this state, notice the four vertical holes visible in the bottom cell. The pads on the lower flexible PCB are visible through these holes; soldering through them connects the signals between the upper and lower flexible PCBs.

![Pre-tinning connection pads on the first flexible PCB](../images/pcb_flex_pretin.webp)

> [!TIP]
> **To prevent poor contact, apply solder to (pre-tin) the pads on the first flexible PCB beforehand.**
>
> As shown in the photo above, pre-tin the four vertical connection pads on the lower (first) flexible PCB first, then place the second flexible PCB on top and solder down through the holes so both boards fuse reliably without contact failures.

Since the power lines are connected via the switch pin holes, power will not be supplied until the switches are actually soldered in place.

Connect the second Board B in the same manner.

Once the boards are assembled to this point, refer to the [Build Guide](../buildguide.md) to assemble them together with the 3D-printed frame and key switches.

---

## Notes

The following procedures are not needed if you are using the provided PCB data as-is. Use them if you want to modify the circuits yourself or visualize schematics from the Verilog circuit descriptions.

### Modifying Circuits & Syncing to KiCad PCB Editor with kinema
In each board directory (such as `board/board_a`), follow these steps to modify circuits and reflect them into KiCad:

1. **Edit Circuit HDL & Static Check (Lint)**:
   - Edit the Verilog files under `src/` (e.g., `src/board_a.v`).
   - Format the code and run static lint checks:
     ```bash
     kinema fmt
     kinema check --stage lint
     ```
2. **Generate Netlist**:
   - Export the netlist file for KiCad:
     ```bash
     kinema netlist -o board_a.net
     ```
3. **Sync with KiCad PCB Editor**:
   - Open the target board (e.g., `board_a.kicad_pcb`) in the KiCad PCB Editor.
   - Select **File → Import → Netlist...** from the menu.
   - Select the generated netlist (e.g., `board_a.net`) and click **Update PCB**.
   - Review changes and save the board.
4. **Design Equivalence Verification**:
   - Automatically verify that the KiCad layout matches the HDL circuit definition:
     ```bash
     kinema check
     ```

### Visualizing Schematic Diagrams with kinema
To visually inspect component connectivity defined in Verilog, you can generate an SVG schematic using `kinema graph` and `netlistsvg`:

```bash
# Output circuit graph JSON and render SVG schematic via netlistsvg
kinema graph | npx --yes netlistsvg -o schematic.svg
```
Opening the generated `schematic.svg` in a web browser or image viewer allows you to review the inter-component wiring graphically.

For detailed specifications and usage instructions, please refer to the [kinema project page](https://github.com/toyoshim-i/kinema).
