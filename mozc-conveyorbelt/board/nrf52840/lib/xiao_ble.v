// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.
(* footprint = "Library:Seeed_XIAO_BLE_NoEdgeHole", prefix = "U" *)
module XIAO_BLE (
    (* pad = "1", etype = "bidirectional" *) inout D0,
    (* pad = "2", etype = "bidirectional" *) inout D1,
    (* pad = "3", etype = "bidirectional" *) inout D2,
    (* pad = "4", etype = "bidirectional" *) inout D3,
    (* pad = "5", etype = "bidirectional" *) inout D4,
    (* pad = "6", etype = "bidirectional" *) inout D5,
    (* pad = "7", etype = "bidirectional" *) inout D6,
    (* pad = "8", etype = "bidirectional" *) inout D7,
    (* pad = "9", etype = "bidirectional" *) inout D8,
    (* pad = "10", etype = "bidirectional" *) inout D9,
    (* pad = "11", etype = "bidirectional" *) inout D10,
    (* pad = "12", etype = "power_out" *) inout V3V3,
    (* pad = "13", etype = "power_in" *) inout GND,
    (* pad = "14", etype = "passive" *) inout V5V,
    (* pad = "15", etype = "power_in" *) inout BAT
);
endmodule
