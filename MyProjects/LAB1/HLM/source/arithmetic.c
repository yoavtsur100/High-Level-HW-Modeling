#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif
//Arithmetic   (OPC[4:3]="01")
#define OP_ADD          0b000
#define OP_SUB          0b001
#define OP_MUL          0b010
#define OP_NEG          0b011

void arithmetic(
  const TOP_TYPE_I*    	  x_i,    // x_i[n-1:0]
  const TOP_TYPE_I*    	  y_i,    // y_i[n-1:0]
  const TOP_OPC_TYPE*     opc_i,
  TOP_TYPE_O*         	  res_o   // res_o[n:0], carry=res_o[n]
)
{
  /*****************************************************************************
    The module is selected by top with OPC[4:3]="01", so (as in the system
    diagram) only OPC[2:0] is decoded here.
    Operations: ADD (X+Y), SUB (X-Y), MUL (X*Y), NEG (two's complement of X).
  *****************************************************************************/
  logic33 x_v; // widest case: n=32 + carry bit
  logic33 y_v; //widest case: n=32 + carry bit
  x_v.sig = x_i->sig;
  y_v.sig = y_i->sig;
  logic3 op_w;  // 3-bit wire = OPC[2:0]
  TOP_TYPE_O res_w;   // internal wire holding the selected result

  op_w.sig = opc_i->sig &0b111;  // a 3-bit field keeps only OPC[2:0]

  switch (op_w.sig) {
    case OP_ADD:  res_w.sig = x_v.sig + y_v.sig;  break;  // 000: Res = X + Y
    case OP_SUB:  res_w.sig = x_v.sig - y_v.sig;  break;  // 001: Res = X - Y
    case OP_MUL:  res_w.sig = x_v.sig * y_v.sig;  break;  // 010: Res = X * Y
    case OP_NEG:  res_w.sig = 0 - x_v.sig;        break;  // 011: Res = neg(X)
    //Real Time:
    //(add OP_xxx define in generic.h)
    //case OP_xxx:  res_w.sig = ...;  break;

    default:      res_w.sig = 0;                  break;  // OPC 12-15 are not defined in the ISA
  }

  res_o->sig = res_w.sig;

}
