#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif

/*******************************************************************************
                                Top module
*******************************************************************************/
void ctrl_unit(
	//Input
  const logic1*    		rst_i,
	const logic1*    		clk_i,
	const logic1*    		ext_ctrl_i,
	
	//Output
  RAM_ADDR_TYPE*					ram1_addr_o,
	RAM_ADDR_TYPE*   				ram2_addr_o,
	logic1* 						    ram2_wre_o,
	logic1* 								buf1_en_o,
	logic1* 								buf2_en_o,
	logic1* 								resbuf_en_o,
	logic1*    							done_o
)
{
	typedef enum state {stateA, stateB, stateC} state;
  static state pr_state, nx_state;
	
	static uint16_t ram1_ptr_v = 0, ram2_ptr_v = 0;
	
	// FSM Lower-section
  if(rst_i->sig == 1) {
	  pr_state = stateA;
  }
  else if(clk_i->sig == 1) {
    pr_state = nx_state;
  }
	
  // FSM Upper-section
  switch(pr_state) {
    
		// to do
		
  }	

}








