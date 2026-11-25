// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.
module board_a (
);
    wire pwr_vcc;
    wire gnd;
    wire sclk;
    wire nld;
    wire sin;
    // Shift register inter-stage serial nets
    wire u6_qh;
    wire u5_qh;
    wire u4_qh;
    wire u3_qh;
    wire u1_qh;
    // Parallel key input nets for U1 (main)
    wire key_a1;
    wire key_b1;
    wire key_c1;
    // Parallel key input nets for U3 (unit21)
    wire key_a21;
    wire key_b21;
    wire key_c21;
    wire key_d21;
    wire key_e21;
    wire key_f21;
    wire key_g21;
    // Parallel key input nets for U4 (unit22)
    wire key_a22;
    wire key_b22;
    wire key_c22;
    wire key_d22;
    wire key_e22;
    wire key_f22;
    wire key_g22;
    wire key_h22;
    // Parallel key input nets for U5 (unit23)
    wire key_a23;
    wire key_b23;
    wire key_c23;
    wire key_d23;
    wire key_e23;
    wire key_f23;
    wire key_g23;
    wire key_h23;
    // Parallel key input nets for U6 (unit24)
    wire key_a24;
    wire key_b24;
    wire key_c24;
    wire key_d24;
    wire key_e24;
    wire key_f24;
    wire key_g24;
    wire key_h24;
    // Decoupling capacitor nearby hubs and pin-wires
    // C1 nearby U1 VCC
    (* nearby *)
    wire vcc_u1;
    wire U1_VCC;
    wire C1_A;

    join j_vcc_u1 (.P(pwr_vcc), .C(vcc_u1));
    join j_U1_VCC (.P(vcc_u1), .C(U1_VCC));
    join j_C1_A (.P(vcc_u1), .C(C1_A));
    // C4 nearby U3 VCC
    (* nearby *)
    wire vcc_u3;
    wire U3_VCC;
    wire C4_A;

    join j_vcc_u3 (.P(pwr_vcc), .C(vcc_u3));
    join j_U3_VCC (.P(vcc_u3), .C(U3_VCC));
    join j_C4_A (.P(vcc_u3), .C(C4_A));
    // C5 nearby U4 VCC
    (* nearby *)
    wire vcc_u4;
    wire U4_VCC;
    wire C5_A;

    join j_vcc_u4 (.P(pwr_vcc), .C(vcc_u4));
    join j_U4_VCC (.P(vcc_u4), .C(U4_VCC));
    join j_C5_A (.P(vcc_u4), .C(C5_A));
    // C6 nearby U5 VCC
    (* nearby *)
    wire vcc_u5;
    wire U5_VCC;
    wire C6_A;

    join j_vcc_u5 (.P(pwr_vcc), .C(vcc_u5));
    join j_U5_VCC (.P(vcc_u5), .C(U5_VCC));
    join j_C6_A (.P(vcc_u5), .C(C6_A));
    // C7 nearby U6 VCC
    (* nearby *)
    wire vcc_u6;
    wire U6_VCC;
    wire C7_A;

    join j_vcc_u6 (.P(pwr_vcc), .C(vcc_u6));
    join j_U6_VCC (.P(vcc_u6), .C(U6_VCC));
    join j_C7_A (.P(vcc_u6), .C(C7_A));
    // Capacitors
    C #(.value("0.1u")) C1 (
        .A(C1_A),
        .B(gnd)
    );
    C #(.value("0.1u")) C4 (
        .A(C4_A),
        .B(gnd)
    );
    C #(.value("0.1u")) C5 (
        .A(C5_A),
        .B(gnd)
    );
    C #(.value("0.1u")) C6 (
        .A(C6_A),
        .B(gnd)
    );
    C #(.value("0.1u")) C7 (
        .A(C7_A),
        .B(gnd)
    );
    // Connectors & Daughterboard Interfaces
    // Control board (nrf52840) signals
    (* dnp *)
    Conn_01x03 J1 (
        .PIN1(u1_qh),
        .PIN2(sclk),
        .PIN3(nld)
    );
    // Control board (nrf52840) power
    (* dnp *)
    Conn_01x02 J2 (
        .PIN1(pwr_vcc),
        .PIN2(gnd)
    );
    // Power board (power) interface (1x01 THT pin headers J3, J4, J5)
    (* dnp *)
    PinHeader_01x01 J3 (
        .PIN1(gnd)
    );
    (* ref = "J4", dnp *)
    PinHeader_01x01 pwr_vcc_hdr (
        .PIN1(pwr_vcc)
    );
    (* ref = "J5", dnp *)
    PinHeader_01x01 pwr_nc_hdr (
        .PIN1()
    );
    // Board B overlap pads (instance names J4-J7 maintain original PCB UUIDs, refdes J6-J9)
    (* ref = "J6", dnp *)
    Conn_01x01 J4 (
        .PIN1(sin)
    );
    (* ref = "J7", dnp *)
    Conn_01x01 J5 (
        .PIN1(sclk)
    );
    (* ref = "J8", dnp *)
    Conn_01x01 J6 (
        .PIN1(nld)
    );
    (* ref = "J9", dnp *)
    Conn_01x01 J7 (
        .PIN1(gnd)
    );
    // Shift Register U1 (main)
    IC_74166 U1 (
        .SER(u3_qh),
        .A(key_a1),
        .B(key_b1),
        .C(key_c1),
        .D(gnd),
        .CLK_INH(gnd),
        .CLK(sclk),
        .GND(gnd),
        .CLR_N(pwr_vcc),
        .E(gnd),
        .F(gnd),
        .G(gnd),
        .QH(u1_qh),
        .H(gnd),
        .SH_LD_N(nld),
        .VCC(U1_VCC)
    );
    // Main keys SW1..SW3 & pull-downs R1..R3
    (* dnp *)
    SW_KailhLowProfile SW1 (
        .PIN1(key_c1),
        .PIN2(pwr_vcc)
    );
    (* dnp *)
    SW_KailhLowProfile SW2 (
        .PIN1(key_b1),
        .PIN2(pwr_vcc)
    );
    (* dnp *)
    SW_KailhLowProfile SW3 (
        .PIN1(key_a1),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R1 (
        .A(gnd),
        .B(key_c1)
    );
    R #(.value("1K")) R2 (
        .A(gnd),
        .B(key_b1)
    );
    R #(.value("1K")) R3 (
        .A(gnd),
        .B(key_a1)
    );
    // Shift Register U3 (unit21)
    IC_74166 U3 (
        .SER(u4_qh),
        .A(key_a21),
        .B(key_b21),
        .C(key_c21),
        .D(key_d21),
        .CLK_INH(gnd),
        .CLK(sclk),
        .GND(gnd),
        .CLR_N(pwr_vcc),
        .E(key_e21),
        .F(key_f21),
        .G(key_g21),
        .QH(u3_qh),
        .H(gnd),
        .SH_LD_N(nld),
        .VCC(U3_VCC)
    );
    R #(.value("10K")) R4 (
        .A(gnd),
        .B(u4_qh)
    );
    (* dnp *)
    SW_KailhLowProfile SW6 (
        .PIN1(key_d21),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R6 (
        .A(gnd),
        .B(key_d21)
    );
    (* dnp *)
    SW_KailhLowProfile SW7 (
        .PIN1(key_g21),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R7 (
        .A(gnd),
        .B(key_g21)
    );
    (* dnp *)
    SW_KailhLowProfile SW8 (
        .PIN1(key_c21),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R8 (
        .A(gnd),
        .B(key_c21)
    );
    (* dnp *)
    SW_KailhLowProfile SW9 (
        .PIN1(key_f21),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R9 (
        .A(gnd),
        .B(key_f21)
    );
    (* dnp *)
    SW_KailhLowProfile SW10 (
        .PIN1(key_b21),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R10 (
        .A(gnd),
        .B(key_b21)
    );
    (* dnp *)
    SW_KailhLowProfile SW11 (
        .PIN1(key_e21),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R11 (
        .A(gnd),
        .B(key_e21)
    );
    (* dnp *)
    SW_KailhLowProfile SW12 (
        .PIN1(key_a21),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R12 (
        .A(gnd),
        .B(key_a21)
    );
    // Shift Register U4 (unit22)
    IC_74166 U4 (
        .SER(u5_qh),
        .A(key_a22),
        .B(key_b22),
        .C(key_c22),
        .D(key_d22),
        .CLK_INH(gnd),
        .CLK(sclk),
        .GND(gnd),
        .CLR_N(pwr_vcc),
        .E(key_e22),
        .F(key_f22),
        .G(key_g22),
        .QH(u4_qh),
        .H(key_h22),
        .SH_LD_N(nld),
        .VCC(U4_VCC)
    );
    R #(.value("10K")) R13 (
        .A(gnd),
        .B(u5_qh)
    );
    (* dnp *)
    SW_KailhLowProfile SW13 (
        .PIN1(key_h22),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R14 (
        .A(gnd),
        .B(key_h22)
    );
    (* dnp *)
    SW_KailhLowProfile SW14 (
        .PIN1(key_d22),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R15 (
        .A(gnd),
        .B(key_d22)
    );
    (* dnp *)
    SW_KailhLowProfile SW15 (
        .PIN1(key_g22),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R16 (
        .A(gnd),
        .B(key_g22)
    );
    (* dnp *)
    SW_KailhLowProfile SW16 (
        .PIN1(key_c22),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R17 (
        .A(gnd),
        .B(key_c22)
    );
    (* dnp *)
    SW_KailhLowProfile SW17 (
        .PIN1(key_f22),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R18 (
        .A(gnd),
        .B(key_f22)
    );
    (* dnp *)
    SW_KailhLowProfile SW18 (
        .PIN1(key_b22),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R19 (
        .A(gnd),
        .B(key_b22)
    );
    (* dnp *)
    SW_KailhLowProfile SW19 (
        .PIN1(key_e22),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R20 (
        .A(gnd),
        .B(key_e22)
    );
    (* dnp *)
    SW_KailhLowProfile SW20 (
        .PIN1(key_a22),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R21 (
        .A(gnd),
        .B(key_a22)
    );
    // Shift Register U5 (unit23)
    IC_74166 U5 (
        .SER(u6_qh),
        .A(key_a23),
        .B(key_b23),
        .C(key_c23),
        .D(key_d23),
        .CLK_INH(gnd),
        .CLK(sclk),
        .GND(gnd),
        .CLR_N(pwr_vcc),
        .E(key_e23),
        .F(key_f23),
        .G(key_g23),
        .QH(u5_qh),
        .H(key_h23),
        .SH_LD_N(nld),
        .VCC(U5_VCC)
    );
    R #(.value("10K")) R22 (
        .A(gnd),
        .B(u6_qh)
    );
    (* dnp *)
    SW_KailhLowProfile SW21 (
        .PIN1(key_h23),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R23 (
        .A(gnd),
        .B(key_h23)
    );
    (* dnp *)
    SW_KailhLowProfile SW22 (
        .PIN1(key_d23),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R24 (
        .A(gnd),
        .B(key_d23)
    );
    (* dnp *)
    SW_KailhLowProfile SW23 (
        .PIN1(key_g23),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R25 (
        .A(gnd),
        .B(key_g23)
    );
    (* dnp *)
    SW_KailhLowProfile SW24 (
        .PIN1(key_c23),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R26 (
        .A(gnd),
        .B(key_c23)
    );
    (* dnp *)
    SW_KailhLowProfile SW25 (
        .PIN1(key_f23),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R27 (
        .A(gnd),
        .B(key_f23)
    );
    (* dnp *)
    SW_KailhLowProfile SW26 (
        .PIN1(key_b23),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R28 (
        .A(gnd),
        .B(key_b23)
    );
    (* dnp *)
    SW_KailhLowProfile SW27 (
        .PIN1(key_e23),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R29 (
        .A(gnd),
        .B(key_e23)
    );
    (* dnp *)
    SW_KailhLowProfile SW28 (
        .PIN1(key_a23),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R30 (
        .A(gnd),
        .B(key_a23)
    );
    // Shift Register U6 (unit24)
    IC_74166 U6 (
        .SER(sin),
        .A(key_a24),
        .B(key_b24),
        .C(key_c24),
        .D(key_d24),
        .CLK_INH(gnd),
        .CLK(sclk),
        .GND(gnd),
        .CLR_N(pwr_vcc),
        .E(key_e24),
        .F(key_f24),
        .G(key_g24),
        .QH(u6_qh),
        .H(key_h24),
        .SH_LD_N(nld),
        .VCC(U6_VCC)
    );
    R #(.value("10K")) R31 (
        .A(gnd),
        .B(sin)
    );
    (* dnp *)
    SW_KailhLowProfile SW29 (
        .PIN1(key_h24),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R32 (
        .A(gnd),
        .B(key_h24)
    );
    (* dnp *)
    SW_KailhLowProfile SW30 (
        .PIN1(key_d24),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R33 (
        .A(gnd),
        .B(key_d24)
    );
    (* dnp *)
    SW_KailhLowProfile SW31 (
        .PIN1(key_g24),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R34 (
        .A(gnd),
        .B(key_g24)
    );
    (* dnp *)
    SW_KailhLowProfile SW32 (
        .PIN1(key_c24),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R35 (
        .A(gnd),
        .B(key_c24)
    );
    (* dnp *)
    SW_KailhLowProfile SW33 (
        .PIN1(key_f24),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R36 (
        .A(gnd),
        .B(key_f24)
    );
    (* dnp *)
    SW_KailhLowProfile SW34 (
        .PIN1(key_b24),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R37 (
        .A(gnd),
        .B(key_b24)
    );
    (* dnp *)
    SW_KailhLowProfile SW35 (
        .PIN1(key_e24),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R38 (
        .A(gnd),
        .B(key_e24)
    );
    (* dnp *)
    SW_KailhLowProfile SW36 (
        .PIN1(key_a24),
        .PIN2(pwr_vcc)
    );
    R #(.value("1K")) R39 (
        .A(gnd),
        .B(key_a24)
    );
endmodule
