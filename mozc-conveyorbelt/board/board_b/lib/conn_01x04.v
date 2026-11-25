// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.
(* footprint = "Connector_PinHeader_2.54mm:PinHeader_1x04_P2.54mm_Vertical", prefix = "J" *)
module Conn_01x04 #(parameter value = "Conn_01x04") (
    (* pad = "1", etype = "passive" *) inout PIN1,
    (* pad = "2", etype = "passive" *) inout PIN2,
    (* pad = "3", etype = "passive" *) inout PIN3,
    (* pad = "4", etype = "passive" *) inout PIN4
);
endmodule
