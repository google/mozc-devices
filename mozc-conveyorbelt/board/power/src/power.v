// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.
module power (
);
    wire pwr_bat;
    wire pwr_vcc;
    wire gnd;

    (* dnp *)
    CR1220 BT1 (
        .PLUS(pwr_bat),
        .MINUS(gnd)
    );
    SW_SPDT SW1 (
        .PIN1(pwr_bat),
        .PIN2(pwr_vcc),
        .PIN3(),
        .SH(gnd)
    );
    C #(.value("10uF")) C1 (
        .A(pwr_vcc),
        .B(gnd)
    );
    (* dnp *)
    Conn_01x01 J1 (
        .PIN1(gnd)
    );
    (* dnp *)
    Conn_01x01 J2 (
        .PIN1(pwr_vcc)
    );
    (* dnp *)
    Conn_01x01 J3 (
        .PIN1()
    );
endmodule
