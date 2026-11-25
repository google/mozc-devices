// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.
module nrf52840 (
);
    wire sig_data;
    wire sig_sclk;
    wire sig_sl;
    wire pwr_bat;
    wire gnd;

    XIAO_BLE U1 (
        .D0(),
        .D1(),
        .D2(),
        .D3(),
        .D4(sig_data),
        .D5(sig_sclk),
        .D6(sig_sl),
        .D7(),
        .D8(),
        .D9(),
        .D10(),
        .V3V3(),
        .GND(gnd),
        .V5V(),
        .BAT(pwr_bat)
    );
    Conn_01x03 J1 (
        .PIN1(sig_data),
        .PIN2(sig_sclk),
        .PIN3(sig_sl)
    );
    Conn_01x02 J2 (
        .PIN1(pwr_bat),
        .PIN2(gnd)
    );
    C #(.value("10uF")) C1 (
        .A(pwr_bat),
        .B(gnd)
    );
endmodule
