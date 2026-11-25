// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.
(* footprint = "Package_SO:TSSOP-16_4.4x5mm_P0.65mm", prefix = "U", property = "LCSC PN=C546649" *)
module IC_74166 #(parameter value = "74166") (
    (* pad = "1", etype = "input" *) inout SER,
    (* pad = "2", etype = "input" *) inout A,
    (* pad = "3", etype = "input" *) inout B,
    (* pad = "4", etype = "input" *) inout C,
    (* pad = "5", etype = "input" *) inout D,
    (* pad = "6", etype = "input" *) inout CLK_INH,
    (* pad = "7", etype = "input" *) inout CLK,
    (* pad = "8", etype = "power_in" *) inout GND,
    (* pad = "9", etype = "input" *) inout CLR_N,
    (* pad = "10", etype = "input" *) inout E,
    (* pad = "11", etype = "input" *) inout F,
    (* pad = "12", etype = "input" *) inout G,
    (* pad = "13", etype = "tri_state" *) inout QH,
    (* pad = "14", etype = "input" *) inout H,
    (* pad = "15", etype = "input" *) inout SH_LD_N,
    (* pad = "16", etype = "power_in", decouple = "required" *) inout VCC
);
endmodule
