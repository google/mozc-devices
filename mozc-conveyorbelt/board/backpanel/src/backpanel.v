// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.
module backpanel (
);
    // Control board (nrf52840) mounting holes (3 + 2 pins)
    (* dnp *)
    PinHeader_01x01 J1 (
        .PIN1()
    );
    (* dnp *)
    PinHeader_01x01 J2 (
        .PIN1()
    );
    (* dnp *)
    PinHeader_01x01 J3 (
        .PIN1()
    );
    (* dnp *)
    PinHeader_01x01 J4 (
        .PIN1()
    );
    (* dnp *)
    PinHeader_01x01 J5 (
        .PIN1()
    );
    // Power board (power) mounting holes (3 pins)
    (* dnp *)
    PinHeader_01x01 J6 (
        .PIN1()
    );
    (* dnp *)
    PinHeader_01x01 J7 (
        .PIN1()
    );
    (* dnp *)
    PinHeader_01x01 J8 (
        .PIN1()
    );
endmodule
