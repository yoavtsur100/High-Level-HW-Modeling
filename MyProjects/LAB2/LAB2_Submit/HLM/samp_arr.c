#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif


void samp_arr(
	//Input
	const logic1*    	rst_i,
	const logic1*    	clk_i,
	const logic1*    	ena_i,
	const TOP_TYPE*		x_i,
	
	//Output
	TOP_TYPE*     		x1_o,
	TOP_TYPE*     		x2_o
) {
	// Register state (Q of DFF1 and DFF2) - static so it persists between clock cycles
	static TOP_TYPE x1_q;
	static TOP_TYPE x2_q;
	// Reset: clear both sig and prev of the two registers
	if (rst_i->sig) {
		TOP_RST(&x1_q);
		TOP_RST(&x2_q);
	}
	//DFF1 samples the new input, DFF2 takes the OLD value of DFF1 (x1_q.prev),
	else if (clk_i ->sig) {
		if (ena_i ->sig){
			x1_q.sig = x_i->sig;
			x2_q.sig = x1_q.prev;
		}
	}
	// Outputs = register values before this edge  ->  X(n-1), X(n-2)
	x1_o->sig = x1_q.prev;
	x2_o->sig = x2_q.prev;
	// End of cycle: store current values in prev for the next clock cycle
	TOP_SYNC(&x1_q);
	TOP_SYNC(&x2_q);
	
	
}
