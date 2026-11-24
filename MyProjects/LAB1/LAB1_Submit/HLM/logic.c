#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif
//Boolean      (OPC[4:3]="11")
#define OP_NOTX         0b000
#define OP_NOTY         0b001
#define OP_OR           0b010
#define OP_AND          0b011
#define OP_XOR          0b100
#define OP_NOR          0b101
#define OP_NAND         0b110
#define OP_XNOR         0b111


void logic(
  const TOP_TYPE_I*    	  x_i,    // x_i[n-1:0]
  const TOP_TYPE_I*    	  y_i,    // y_i[n-1:0]
  const TOP_OPC_TYPE*     opc_i,
  TOP_TYPE_O*         	  res_o   // res_o[n:0], carry=res_o[n]=0
)
{
  /*****************************************************************************
    Logic (Boolean) module - pure combinational.
    The module is selected by top with OPC[4:3]="11", so (as in the system
    diagram) only OPC[2:0] is decoded here.
  *****************************************************************************/

  logic3 op_w;  // 3-bit wire = OPC[2:0]
  TOP_TYPE_O res_w;   // internal wire holding the selected result

  op_w.sig = opc_i->sig &0b111;   // a 3-bit field keeps only OPC[2:0]
  switch (op_w.sig) {
    case OP_NOTX:  res_w.sig = ~x_i->sig;               break;  // 000: Res = NOT(X)
    case OP_NOTY:  res_w.sig = ~y_i->sig;               break;  // 001: Res = NOT(Y)
    case OP_OR:    res_w.sig =   x_i->sig | y_i->sig;   break;  // 010: Res = X OR Y
    case OP_AND:   res_w.sig =   x_i->sig & y_i->sig;   break;  // 011: Res = X AND Y
    case OP_XOR:   res_w.sig =   x_i->sig ^ y_i->sig;   break;  // 100: Res = X XOR Y
    case OP_NOR:   res_w.sig = ~(x_i->sig | y_i->sig);  break;  // 101: Res = X NOR Y
    case OP_NAND:  res_w.sig = ~(x_i->sig & y_i->sig);  break;  // 110: Res = X NAND Y
    case OP_XNOR:  res_w.sig = ~(x_i->sig ^ y_i->sig);  break;  // 111: Res = X XNOR Y
    default:       res_w.sig = 0;                       break;  // unreachable (all 8 codes used)
  }

  res_o->sig = res_w.sig;
}

