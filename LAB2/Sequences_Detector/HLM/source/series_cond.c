#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif


void series_cond(
	//Input
  const TOP_TYPE*		x1_i,
  const TOP_TYPE*		x2_i,
	const logic8*			detecode_i,
	const logic8*			coef1_i,
	const logic8*			coef2_i,
	
	//Output
  logic1*						valid_o
)
{
	uint32_t lhc_v, rhc_v;

  switch(detecode_i->sig){
		case 0:
			lhc_v = x1_i->prev & TOLERANCE_SEL0BITMASK;
			rhc_v = (0x80 & coef1_i->sig) ? x2_i->prev + (0xFFFFFF00 | coef1_i->sig) : x2_i->prev + coef1_i->sig;
			rhc_v = rhc_v & TOLERANCE_SEL0BITMASK;
			valid_o->sig = (lhc_v == rhc_v);
			break;
		case 1:
			lhc_v = x1_i->prev & TOLERANCE_SEL1BITMASK;
			rhc_v = (coef2_i->sig * x2_i->prev) & TOP_MASK;			
			rhc_v = rhc_v & TOLERANCE_SEL1BITMASK;
			valid_o->sig = (lhc_v == rhc_v);
			break;
		case 2:
			lhc_v = x1_i->prev & TOLERANCE_SEL2BITMASK;
			rhc_v = (coef2_i->sig * x2_i->prev) & TOP_MASK;
			rhc_v = (0x80 & coef1_i->sig) ? rhc_v + (0xFFFFFF00 | coef1_i->sig) : rhc_v + coef1_i->sig;
			rhc_v = rhc_v & TOLERANCE_SEL2BITMASK;
			valid_o->sig = (lhc_v == rhc_v);
			break;
		default: valid_o->sig = 0;
	}

}

