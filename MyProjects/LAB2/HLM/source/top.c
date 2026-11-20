#include "samp_arr.c"
#include "series_cnt.c"
#include "series_cond.c"
/*******************************************************************************
                                Top module
*******************************************************************************/
void top(
	//Input
  const logic1*    		rst_i,
	const logic1*    		clk_i,
	const logic1*    		ena_i,
  const TOP_TYPE*    	x_i,
  const logic8*				detecode_i,
	const logic8*				coef1_i,
	const logic8*				coef2_i,
	const logic8*				len_i,		// maximum series length is 255
	
	//Output
  logic1*         	detect_o
)
{
	// Internal wires between the sub-modules.
	TOP_TYPE	x1_w;		// X(n-1): samp_arr -> series_cond
	TOP_TYPE	x2_w;		// X(n-2): samp_arr -> series_cond
	logic1		valid_w;	// series condition holds: series_cond -> series_cnt

	// Two-sample  DFFs, outputs X(n-1) and X(n-2)
	samp_arr(rst_i, clk_i, ena_i, x_i, &x1_w, &x2_w);

	// Series condition circuit (combinational): valid=1 if the condition selected
	series_cond(&x1_w, &x2_w, detecode_i, coef1_i, coef2_i, &valid_w);

	// Indicator of valid series elements
	series_cnt(rst_i, clk_i, ena_i, &valid_w, len_i, detect_o);
}






