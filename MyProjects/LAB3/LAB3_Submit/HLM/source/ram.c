#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif

/*******************************************************************************
                                RAM module
*******************************************************************************/
void ram(
	//Input
	const logic1* 					clk_i,
	const logic1* 					wre_i,
	const RAM_ADDR_TYPE* 		addr_i,
	const RAM_DATA_TYPE* 		data_wr_i,

	// Attributes
	const uint16_t	  			depth,
	RAM_WORD_TYPE*					MEM,
	
	//Output
	RAM_DATA_TYPE* 					data_rd_o
)
{
	static RAM_ADDR_TYPE addr_q;	 
	
	if(clk_i->sig){
		if(addr_i->sig < depth)
			addr_q.sig = addr_i->sig;
		if(wre_i->sig)	
			MEM[addr_q.sig] = data_wr_i->sig;
	}
	
	data_rd_o->sig = MEM[addr_q.sig]; 				
}

