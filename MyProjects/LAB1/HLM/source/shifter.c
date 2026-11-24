#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif
//Shift        (OPC[4:3]="10")
#define OP_SHL          0b000
#define OP_SHR          0b011
#define OP_RLA          0b110

void shifter(
  const TOP_TYPE_I*    	  x_i,      // x_i[n-1:0]
  const TOP_TYPE_I*    	  y_i,      // y_i[n-1:0]
  const TOP_OPC_TYPE*     opc_i,
  TOP_TYPE_O*         	  res_o     // res_o[n:0], carry=res_o[n]
)
{
	logic1 carry_w;               // Last bit shifted out
	TOP_TYPE_O x_v;
	x_v.sig = x_i->sig;

	TOP_TYPE_O res_w;   // internal wire holding the selected result

	logic3 op_w;            // 3-bit wire = OPC[2:0]
	op_w.sig = opc_i->sig &0b111;   // a 3-bit field keeps only OPC[2:0]

	TOP_TYPE_I q_v;
	q_v.sig = y_i->sig & SHIFT_MASK; //q = y(log_2(n)....0)


	switch (op_w.sig) {
		case OP_SHL: res_w.sig = x_v.sig << q_v.sig; break;		// bit n = X(n-q) = carry, automatically
		case OP_SHR:
			carry_w.sig = 0;								// q=0: no bit shifted out
			if (q_v.sig !=0) {
				carry_w.sig = (x_v.sig >> (q_v.sig-1)) & 1; // X(q-1) = last bit shifted out
			}
			// shift right Q times and then OR with Carry in MSB | change to 1 if carry=1 else 0. carry need to be in bit n
			res_w.sig = (x_v.sig >> q_v.sig) | (carry_w.sig ? TOP_MSBMASK_O : 0);
			break;
		case OP_RLA:  res_w.sig = x_v.sig <<1;  break;		// RLA = SHL by 1, carry = X(n-1)
		//Real Time:
		//(add OP_xxx define in generic.h)
		//case OP_xxx:  res_w.sig = ...;  break;

		default:      res_w.sig = 0; break;  // OPC 17,18,20,21,23 are not defined in the ISA
	}

	res_o->sig = res_w.sig;
	
}
