#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif


void series_cnt(
	//Input
  const logic1*   rst_i,
	const logic1*   clk_i,
	const logic1*   ena_i,
	const logic1*   valid_i,
  const logic8*		len_i,		// maximum series length is 255
	
	//Output
  logic1*     		detect_o
)
{
  static logic1 detect_q;
	static uint8_t  cnt_v;

  if(rst_i->sig){
		logic1_rst(&detect_q);
		cnt_v = 0;
	}
	else if(clk_i->sig){
		if(ena_i->sig){
			cnt_v = (valid_i->sig) ? cnt_v+1 : 0;
			detect_q.sig = (cnt_v >= len_i->sig);
		}
	}
	
	detect_o->sig = detect_q.sig;
}

