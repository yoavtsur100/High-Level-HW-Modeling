#include "arithmetic.c"
#include "logic.c"
#include "shifter.c"

/*******************************************************************************
                                Top module
*******************************************************************************/
void top(
  const TOP_TYPE_I*    	  x_i,        // x_i[n-1:0]
  const TOP_TYPE_I*    	  y_i,        // y_i[n-1:0]
  const TOP_OPC_TYPE*     opc_i,
  TOP_TYPE_O*         	  alures_o,   // alures_o[n:0]
  logic1*         	      Cflag_o,
  logic1*         	      Nflag_o,
  logic1*         	      Zflag_o,
  logic1*         	      Vflag_o
) {
    TOP_TYPE_I arith_sel_w;     // output of "==01" (n bits)
    arith_sel_w.sig = ((opc_i->sig & ALU_MODULE_MASK) == ARITHMETIC_SEL) ? TOP_MASK_I : 0;
    TOP_TYPE_I logic_sel_w;     // output of "==11" (n bits)
    logic_sel_w.sig = ((opc_i->sig & ALU_MODULE_MASK) == LOGIC_SEL)   ? TOP_MASK_I : 0;
    TOP_TYPE_I shift_sel_w;     // output of "==10" (n bits)
    shift_sel_w.sig = ((opc_i->sig & ALU_MODULE_MASK) == SHIFTER_SEL) ? TOP_MASK_I : 0;

    //AND Gate:
    TOP_TYPE_I x_arith_w, y_arith_w;
    x_arith_w.sig = x_i->sig & arith_sel_w.sig;
    y_arith_w.sig = y_i->sig & arith_sel_w.sig;
    TOP_TYPE_I x_log_w, y_log_w;
    x_log_w.sig = x_i->sig & logic_sel_w.sig;
    y_log_w.sig = y_i->sig & logic_sel_w.sig;
    TOP_TYPE_I x_shift_w, y_shift_w;
    x_shift_w.sig = x_i->sig & shift_sel_w.sig;
    y_shift_w.sig = y_i->sig & shift_sel_w.sig;
    
    //Call to Sub Modules:
    TOP_TYPE_O res_arith_w;
    arithmetic(&x_arith_w, &y_arith_w, opc_i, &res_arith_w);
    TOP_TYPE_O res_log_w;
    logic     (&x_log_w, &y_log_w, opc_i, &res_log_w);
    TOP_TYPE_O res_shift_w;
    shifter   (&x_shift_w, &y_shift_w, opc_i, &res_shift_w);

    //Mux:
    TOP_TYPE_O alures_w;        // MUX output (n+1 bits)
    switch (opc_i->sig & ALU_MODULE_MASK) {     // OPC[4:3]
        case ARITHMETIC_SEL:     alures_w.sig = res_arith_w.sig;  break;   // "01"
        case LOGIC_SEL:          alures_w.sig = res_log_w.sig;    break;   // "11"
        case SHIFTER_SEL:        alures_w.sig = res_shift_w.sig;  break;   // "10"
        default:                 alures_w.sig = 0;                break;   // "00" - no module
    }
    //Flags:

    //Negative:
    Nflag_o->sig = (alures_w.sig & TOP_MSBMASK_I) ? 1 : 0; // bit n-1 .
    //Carry:
    Cflag_o->sig = (alures_w.sig & TOP_MSBMASK_O) ? 1 : 0; // bit n .
    //Zero:
    Zflag_o->sig = (alures_w.sig & TOP_MASK_I) ? 0 : 1;
    //Overflow:
    /*****************************************************************************
                        Truth Table: Overflow
       x            y              result         V
       0            0                 1            1 add
       0            1                 1            1 sub
       1            0                 0            1 sub
       1            1                 0            1 add

    Add:  Overflow = (X(n-1) XOR res(n-1))  AND (Y(n-1) XOR res(n-1))
    Sub:  Overflow = (X(n-1) XOR Y(n-1))    AND (X(n-1) XOR res(n-1))
  *****************************************************************************/

    logic1 x_sign_w , y_sign_w, res_sign_w;     //X(n-1), Y(n-1), R(n-1)
    x_sign_w.sig = (x_i->sig   & TOP_MSBMASK_I) ? 1 : 0;
    y_sign_w.sig = (y_i->sig & TOP_MSBMASK_I) ? 1 : 0;
    res_sign_w.sig = (alures_w.sig & TOP_MSBMASK_I) ? 1 : 0;
    switch (opc_i->sig ) {// OPC[4:0]
        case ADD: Vflag_o->sig = (x_sign_w.sig ^ res_sign_w.sig) & (y_sign_w.sig ^ res_sign_w.sig); break;
        case SUB: Vflag_o->sig = (x_sign_w.sig ^ y_sign_w.sig) & (x_sign_w.sig ^ res_sign_w.sig); break;
        default:  Vflag_o->sig = 0; break;

    }
    alures_o->sig = alures_w.sig;
}