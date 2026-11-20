#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif

#define CNT_MAX		0xFF	// saturation value of the 8-bit counter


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
	// Registers - static so they keep their value between clock cycles
	static logic8 cnt_q;		// number of consecutive valid cycles
	static logic1 detect_q;		// registered detection output

	if (rst_i->sig) {
		// Reset: clear the counter and the detection output
		logic8_rst(&cnt_q);
		logic1_rst(&detect_q);
	}
	else if (clk_i->sig) {
		if (ena_i->sig) {
			if (valid_i->sig) {
				// Count the current valid cycle (saturate at 255)
				if (cnt_q.sig < CNT_MAX)
					cnt_q.sig = cnt_q.sig + 1;

				// Series detected when at least len valid cycles in a row
				if (cnt_q.sig >= len_i->sig)
					detect_q.sig = 1;
				else
					detect_q.sig = 0;
			}
			else {
				// Invalid cycle breaks the consecutive series
				cnt_q.sig = 0;
				detect_q.sig = 0;
			}
		}
	}

	// Output
	detect_o->sig = detect_q.sig;
}



