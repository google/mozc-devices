// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.
module board_b (
);
    wire pwr_5v;
    wire gnd;
    wire sclk;
    wire nld;
    wire sin;
    wire sout;
    // Shift register inter-stage serial nets
    wire u11_qh;
    wire u10_qh;
    wire u9_qh;
    wire u8_qh;
    // Parallel key input nets for U7 (unit31)
    wire key_a31;
    wire key_b31;
    wire key_c31;
    wire key_d31;
    wire key_e31;
    wire key_f31;
    wire key_g31;
    wire key_h31;
    // Parallel key input nets for U8 (unit32)
    wire key_a32;
    wire key_b32;
    wire key_c32;
    wire key_d32;
    wire key_e32;
    wire key_f32;
    wire key_g32;
    wire key_h32;
    // Parallel key input nets for U9 (unit33)
    wire key_a33;
    wire key_b33;
    wire key_c33;
    wire key_d33;
    wire key_e33;
    wire key_f33;
    wire key_g33;
    wire key_h33;
    // Parallel key input nets for U10 (unit34)
    wire key_a34;
    wire key_b34;
    wire key_c34;
    wire key_d34;
    wire key_e34;
    wire key_f34;
    wire key_g34;
    wire key_h34;
    // Parallel key input nets for U11 (unit35)
    wire key_a35;
    wire key_b35;
    wire key_c35;
    wire key_d35;
    wire key_e35;
    wire key_f35;
    wire key_g35;
    wire key_h35;
    // Decoupling capacitor nearby hubs and pin-wires
    // C8 nearby U7 VCC
    (* nearby *)
    wire vcc_u7;
    wire U7_VCC;
    wire C8_A;

    join j_vcc_u7 (.P(pwr_5v), .C(vcc_u7));
    join j_U7_VCC (.P(vcc_u7), .C(U7_VCC));
    join j_C8_A (.P(vcc_u7), .C(C8_A));
    // C9 nearby U8 VCC
    (* nearby *)
    wire vcc_u8;
    wire U8_VCC;
    wire C9_A;

    join j_vcc_u8 (.P(pwr_5v), .C(vcc_u8));
    join j_U8_VCC (.P(vcc_u8), .C(U8_VCC));
    join j_C9_A (.P(vcc_u8), .C(C9_A));
    // C10 nearby U9 VCC
    (* nearby *)
    wire vcc_u9;
    wire U9_VCC;
    wire C10_A;

    join j_vcc_u9 (.P(pwr_5v), .C(vcc_u9));
    join j_U9_VCC (.P(vcc_u9), .C(U9_VCC));
    join j_C10_A (.P(vcc_u9), .C(C10_A));
    // C11 nearby U10 VCC
    (* nearby *)
    wire vcc_u10;
    wire U10_VCC;
    wire C11_A;

    join j_vcc_u10 (.P(pwr_5v), .C(vcc_u10));
    join j_U10_VCC (.P(vcc_u10), .C(U10_VCC));
    join j_C11_A (.P(vcc_u10), .C(C11_A));
    // C12 nearby U11 VCC
    (* nearby *)
    wire vcc_u11;
    wire U11_VCC;
    wire C12_A;

    join j_vcc_u11 (.P(pwr_5v), .C(vcc_u11));
    join j_U11_VCC (.P(vcc_u11), .C(U11_VCC));
    join j_C12_A (.P(vcc_u11), .C(C12_A));
    // Capacitors
    C #(.value("0.1u")) C8 (
        .A(C8_A),
        .B(gnd)
    );
    C #(.value("0.1u")) C9 (
        .A(C9_A),
        .B(gnd)
    );
    C #(.value("0.1u")) C10 (
        .A(C10_A),
        .B(gnd)
    );
    C #(.value("0.1u")) C11 (
        .A(C11_A),
        .B(gnd)
    );
    C #(.value("0.1u")) C12 (
        .A(C12_A),
        .B(gnd)
    );
    // Connectors & Solder Pads
    (* dnp *)
    Conn_01x04 J3 (
        .PIN1(sout),
        .PIN2(sclk),
        .PIN3(nld),
        .PIN4(gnd)
    );
    (* dnp *)
    Conn_01x01 J9 (
        .PIN1(sin)
    );
    (* dnp *)
    Conn_01x01 J10 (
        .PIN1(sclk)
    );
    (* dnp *)
    Conn_01x01 J11 (
        .PIN1(nld)
    );
    (* dnp *)
    Conn_01x01 J12 (
        .PIN1(gnd)
    );
    // Extra alternative thumb switches (unconnected pad 1)
    (* dnp *)
    SW_KailhLowProfile SW117 (
        .PIN1(),
        .PIN2(pwr_5v)
    );
    (* dnp *)
    SW_KailhLowProfile SW119 (
        .PIN1(),
        .PIN2(pwr_5v)
    );
    (* dnp *)
    SW_KailhLowProfile SW121 (
        .PIN1(),
        .PIN2(pwr_5v)
    );
    (* dnp *)
    SW_KailhLowProfile SW123 (
        .PIN1(),
        .PIN2(pwr_5v)
    );
    // Shift Register U7 (unit31)
    IC_74166 U7 (
        .SER(u8_qh),
        .A(key_a31),
        .B(key_b31),
        .C(key_c31),
        .D(key_d31),
        .CLK_INH(gnd),
        .CLK(sclk),
        .GND(gnd),
        .CLR_N(pwr_5v),
        .E(key_e31),
        .F(key_f31),
        .G(key_g31),
        .QH(sout),
        .H(key_h31),
        .SH_LD_N(nld),
        .VCC(U7_VCC)
    );
    R #(.value("10K")) R40 (
        .A(gnd),
        .B(u8_qh)
    );
    (* dnp *)
    SW_KailhLowProfile SW37 (
        .PIN1(key_h31),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R41 (
        .A(gnd),
        .B(key_h31)
    );
    (* dnp *)
    SW_KailhLowProfile SW38 (
        .PIN1(key_d31),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R42 (
        .A(gnd),
        .B(key_d31)
    );
    (* dnp *)
    SW_KailhLowProfile SW39 (
        .PIN1(key_g31),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R43 (
        .A(gnd),
        .B(key_g31)
    );
    (* dnp *)
    SW_KailhLowProfile SW40 (
        .PIN1(key_c31),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R44 (
        .A(gnd),
        .B(key_c31)
    );
    (* dnp *)
    SW_KailhLowProfile SW41 (
        .PIN1(key_f31),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R45 (
        .A(gnd),
        .B(key_f31)
    );
    (* dnp *)
    SW_KailhLowProfile SW42 (
        .PIN1(key_b31),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R46 (
        .A(gnd),
        .B(key_b31)
    );
    (* dnp *)
    SW_KailhLowProfile SW43 (
        .PIN1(key_e31),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R47 (
        .A(gnd),
        .B(key_e31)
    );
    (* dnp *)
    SW_KailhLowProfile SW44 (
        .PIN1(key_a31),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R48 (
        .A(gnd),
        .B(key_a31)
    );
    // Shift Register U8 (unit32)
    IC_74166 U8 (
        .SER(u9_qh),
        .A(key_a32),
        .B(key_b32),
        .C(key_c32),
        .D(key_d32),
        .CLK_INH(gnd),
        .CLK(sclk),
        .GND(gnd),
        .CLR_N(pwr_5v),
        .E(key_e32),
        .F(key_f32),
        .G(key_g32),
        .QH(u8_qh),
        .H(key_h32),
        .SH_LD_N(nld),
        .VCC(U8_VCC)
    );
    R #(.value("10K")) R49 (
        .A(gnd),
        .B(u9_qh)
    );
    (* dnp *)
    SW_KailhLowProfile SW45 (
        .PIN1(key_h32),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R50 (
        .A(gnd),
        .B(key_h32)
    );
    (* dnp *)
    SW_KailhLowProfile SW46 (
        .PIN1(key_d32),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R51 (
        .A(gnd),
        .B(key_d32)
    );
    (* dnp *)
    SW_KailhLowProfile SW47 (
        .PIN1(key_g32),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R52 (
        .A(gnd),
        .B(key_g32)
    );
    (* dnp *)
    SW_KailhLowProfile SW48 (
        .PIN1(key_c32),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R53 (
        .A(gnd),
        .B(key_c32)
    );
    (* dnp *)
    SW_KailhLowProfile SW49 (
        .PIN1(key_f32),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R54 (
        .A(gnd),
        .B(key_f32)
    );
    (* dnp *)
    SW_KailhLowProfile SW50 (
        .PIN1(key_b32),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R55 (
        .A(gnd),
        .B(key_b32)
    );
    (* dnp *)
    SW_KailhLowProfile SW51 (
        .PIN1(key_e32),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R56 (
        .A(gnd),
        .B(key_e32)
    );
    (* dnp *)
    SW_KailhLowProfile SW52 (
        .PIN1(key_a32),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R57 (
        .A(gnd),
        .B(key_a32)
    );
    // Shift Register U9 (unit33)
    IC_74166 U9 (
        .SER(u10_qh),
        .A(key_a33),
        .B(key_b33),
        .C(key_c33),
        .D(key_d33),
        .CLK_INH(gnd),
        .CLK(sclk),
        .GND(gnd),
        .CLR_N(pwr_5v),
        .E(key_e33),
        .F(key_f33),
        .G(key_g33),
        .QH(u9_qh),
        .H(key_h33),
        .SH_LD_N(nld),
        .VCC(U9_VCC)
    );
    R #(.value("10K")) R58 (
        .A(gnd),
        .B(u10_qh)
    );
    (* dnp *)
    SW_KailhLowProfile SW53 (
        .PIN1(key_h33),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R59 (
        .A(gnd),
        .B(key_h33)
    );
    (* dnp *)
    SW_KailhLowProfile SW54 (
        .PIN1(key_d33),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R60 (
        .A(gnd),
        .B(key_d33)
    );
    (* dnp *)
    SW_KailhLowProfile SW55 (
        .PIN1(key_g33),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R61 (
        .A(gnd),
        .B(key_g33)
    );
    (* dnp *)
    SW_KailhLowProfile SW56 (
        .PIN1(key_c33),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R62 (
        .A(gnd),
        .B(key_c33)
    );
    (* dnp *)
    SW_KailhLowProfile SW57 (
        .PIN1(key_f33),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R63 (
        .A(gnd),
        .B(key_f33)
    );
    (* dnp *)
    SW_KailhLowProfile SW58 (
        .PIN1(key_b33),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R64 (
        .A(gnd),
        .B(key_b33)
    );
    (* dnp *)
    SW_KailhLowProfile SW59 (
        .PIN1(key_e33),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R65 (
        .A(gnd),
        .B(key_e33)
    );
    (* dnp *)
    SW_KailhLowProfile SW60 (
        .PIN1(key_a33),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R66 (
        .A(gnd),
        .B(key_a33)
    );
    // Shift Register U10 (unit34)
    IC_74166 U10 (
        .SER(u11_qh),
        .A(key_a34),
        .B(key_b34),
        .C(key_c34),
        .D(key_d34),
        .CLK_INH(gnd),
        .CLK(sclk),
        .GND(gnd),
        .CLR_N(pwr_5v),
        .E(key_e34),
        .F(key_f34),
        .G(key_g34),
        .QH(u10_qh),
        .H(key_h34),
        .SH_LD_N(nld),
        .VCC(U10_VCC)
    );
    R #(.value("10K")) R67 (
        .A(gnd),
        .B(u11_qh)
    );
    (* dnp *)
    SW_KailhLowProfile SW61 (
        .PIN1(key_h34),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R68 (
        .A(gnd),
        .B(key_h34)
    );
    (* dnp *)
    SW_KailhLowProfile SW62 (
        .PIN1(key_d34),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R69 (
        .A(gnd),
        .B(key_d34)
    );
    (* dnp *)
    SW_KailhLowProfile SW63 (
        .PIN1(key_g34),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R70 (
        .A(gnd),
        .B(key_g34)
    );
    (* dnp *)
    SW_KailhLowProfile SW64 (
        .PIN1(key_c34),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R71 (
        .A(gnd),
        .B(key_c34)
    );
    (* dnp *)
    SW_KailhLowProfile SW65 (
        .PIN1(key_f34),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R72 (
        .A(gnd),
        .B(key_f34)
    );
    (* dnp *)
    SW_KailhLowProfile SW66 (
        .PIN1(key_b34),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R73 (
        .A(gnd),
        .B(key_b34)
    );
    (* dnp *)
    SW_KailhLowProfile SW67 (
        .PIN1(key_e34),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R74 (
        .A(gnd),
        .B(key_e34)
    );
    (* dnp *)
    SW_KailhLowProfile SW68 (
        .PIN1(key_a34),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R75 (
        .A(gnd),
        .B(key_a34)
    );
    // Shift Register U11 (unit35)
    IC_74166 U11 (
        .SER(sin),
        .A(key_a35),
        .B(key_b35),
        .C(key_c35),
        .D(key_d35),
        .CLK_INH(gnd),
        .CLK(sclk),
        .GND(gnd),
        .CLR_N(pwr_5v),
        .E(key_e35),
        .F(key_f35),
        .G(key_g35),
        .QH(u11_qh),
        .H(key_h35),
        .SH_LD_N(nld),
        .VCC(U11_VCC)
    );
    R #(.value("10K")) R76 (
        .A(gnd),
        .B(sin)
    );
    (* dnp *)
    SW_KailhLowProfile SW69 (
        .PIN1(key_h35),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R77 (
        .A(gnd),
        .B(key_h35)
    );
    (* dnp *)
    SW_KailhLowProfile SW70 (
        .PIN1(key_d35),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R78 (
        .A(gnd),
        .B(key_d35)
    );
    (* dnp *)
    SW_KailhLowProfile SW71 (
        .PIN1(key_g35),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R79 (
        .A(gnd),
        .B(key_g35)
    );
    (* dnp *)
    SW_KailhLowProfile SW72 (
        .PIN1(key_c35),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R80 (
        .A(gnd),
        .B(key_c35)
    );
    (* dnp *)
    SW_KailhLowProfile SW73 (
        .PIN1(key_f35),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R81 (
        .A(gnd),
        .B(key_f35)
    );
    (* dnp *)
    SW_KailhLowProfile SW74 (
        .PIN1(key_b35),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R82 (
        .A(gnd),
        .B(key_b35)
    );
    (* dnp *)
    SW_KailhLowProfile SW75 (
        .PIN1(key_e35),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R83 (
        .A(gnd),
        .B(key_e35)
    );
    (* dnp *)
    SW_KailhLowProfile SW76 (
        .PIN1(key_a35),
        .PIN2(pwr_5v)
    );
    R #(.value("1K")) R84 (
        .A(gnd),
        .B(key_a35)
    );
endmodule
