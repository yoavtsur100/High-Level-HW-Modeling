#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif

#define DCode0		0b00000000
#define DCode1		0b00000001
#define DCode2		0b00000010

void series_cond(
	//Input
  TOP_TYPE*					x1_i,
  TOP_TYPE*					x2_i,
	const logic8*			detecode_i,
	const logic8*			coef1_i,
	const logic8*			coef2_i,
	
	//Output
  logic1*						valid_o
)
{
	logic1 valid_w;
	TOP_TYPE coef1_signext, coef2_signext;
	coef1_signext.sig = coef1_i->sig;
	coef2_signext.sig = coef2_i->sig;
	TOP_TYPE calcx_w;
	TOP_TYPE tol_mask_w;	// tolerance mask of the selected detection code (from generic.h)
	logic1   code_ok_w;		// 1 = detecode is a legal code (0..2)

	//Sign Extension (if its Negative number MSB=1)
	//TOP_MASK & ~0xFF = 0xFF00
	if (coef1_i->sig & 0x80)
		coef1_signext.sig = coef1_signext.sig | (TOP_MASK & ~0xFF);

	if (coef2_i->sig & 0x80)
		coef2_signext.sig = coef2_signext.sig | (TOP_MASK & ~0xFF);

	code_ok_w.sig = 1;
	switch (detecode_i->sig) {
		case DCode0:
			calcx_w.sig    = x2_i->sig + coef1_signext.sig;
			tol_mask_w.sig = TOLERANCE_SEL0BITMASK;
			break;
		case DCode1:
			calcx_w.sig    = coef2_signext.sig * x2_i->sig;
			tol_mask_w.sig = TOLERANCE_SEL1BITMASK;
			break;
		case DCode2:
			calcx_w.sig    = (coef2_signext.sig * x2_i->sig) + coef1_signext.sig;
			tol_mask_w.sig = TOLERANCE_SEL2BITMASK;
			break;
		default:	// illegal detection code -> series condition never holds
			calcx_w.sig    = 0;
			tol_mask_w.sig = TOP_MASK;
			code_ok_w.sig  = 0;
			break;
	}
	// Tolerance check: the mask clears the tolerated LSBs on BOTH sides , and with zero)
	valid_w.sig = code_ok_w.sig &&
	              ((x1_i->sig & tol_mask_w.sig) == (calcx_w.sig & tol_mask_w.sig));

	valid_o->sig = valid_w.sig;
}

