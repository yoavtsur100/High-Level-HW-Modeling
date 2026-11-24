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
  
  // Default outputs (Mealy)
  buf1_en_o   -> sig = 0;
  buf2_en_o   -> sig = 0;
  resbuf_en_o -> sig = 0;
  ram2_wre_o  -> sig = 0;
  done_o      -> sig = 0;
  ram1_addr_o -> sig = ram1_ptr_v;
  ram2_addr_o -> sig = ram2_ptr_v;
  
  switch(pr_state) {
  	case  stateA:
  		// A->A (rst=1 OR ext_ctrl=1)  : idle
  		// A->B (rst=0 AND ext_ctrl=0) : start - RAM1[0] -> BUF1
  		if (rst_i->sig || ext_ctrl_i->sig)
  		{
  			ram1_ptr_v = 0;
  			ram2_ptr_v = 0;
  			ram1_addr_o -> sig = ram1_ptr_v;
  			ram2_addr_o -> sig = ram2_ptr_v;
  			nx_state = stateA;
  		}
  		else if (rst_i->sig == 0 && ext_ctrl_i->sig == 0)
  		{
  			buf1_en_o -> sig = 1;
  			nx_state = stateB;
  		}
  		break;

  	case  stateB:
  		// B->C regular    (ram2_ptr<1024 AND ram1_ptr<1023) : RAM1[i+1] -> BUF2, kernel -> RESBUF
  		// B->C last pixel (ram2_ptr<1024 AND ram1_ptr=1023) : RAM1[1023] again  -> RAM2[1023]=RAM1[1023]
  		// B->A            (ram2_ptr=1024)                   : all pixels written - done
  		if (ram2_ptr_v < 1024 && ram1_ptr_v < 1023)
  		{
  			ram1_ptr_v++;
  			ram1_addr_o -> sig = ram1_ptr_v;   // address after ++
  			buf2_en_o   -> sig = 1;
  			resbuf_en_o -> sig = 1;
  			nx_state = stateC;
  		}
  		else if (ram2_ptr_v < 1024 && ram1_ptr_v == 1023)
  		{
  			buf2_en_o   -> sig = 1;
  			resbuf_en_o -> sig = 1;
  			nx_state = stateC;
  		}
  		else if (ram2_ptr_v == 1024)
  		{
  			done_o -> sig = 1;                 // ram2_addr = 1024 -> 0 (10 bit), set by default above
  			ram1_ptr_v = 0;
  			ram2_ptr_v = 0;
  			nx_state = stateA;
  		}
  		break;

  	case  stateC:
  		// C->B always : RESBUF -> RAM2[ram2_ptr], RAM1[i+1] -> BUF1 (next pixel)
  		buf1_en_o  -> sig = 1;
  		ram2_wre_o -> sig = 1;             // ram2_addr = ram2_ptr (default above, before ++)
  		ram2_ptr_v++;
  		nx_state = stateB;
  		break;

  	default:
  		// illegal state recovery: go back to idle
  		nx_state = stateA;
  		break;
  }

}
