#include "ram.c"
#include "ctrl_unit.c"

/*******************************************************************************
                                Top module
*******************************************************************************/
void top(
	//Input
  const logic1*    				rst_i,
	const logic1*    				clk_i,
  const RAM_DATA_TYPE*		memi_data_wr_i,
  const RAM_ADDR_TYPE*		memi_addr_i,
	const logic1*						memi_wre_i,
	const RAM_ADDR_TYPE*		memo_addr_i,
	const logic1*						ext_ctrl_i,
	
	//Output
  RAM_DATA_TYPE*         	memo_data_rd_o,
	logic1*									done_o
)
{

	static RAM_WORD_TYPE mem1[MEM_DEPTH], mem2[MEM_DEPTH];		// memory modeling
	static RAM_DATA_TYPE buf1_l, buf2_l, resbuf_l;						// memory modeling
	static RAM_DATA_TYPE ram1data_rd_q, ram2data_rd_q;				// simulation-cycle static elements
	static RAM_ADDR_TYPE ctrl_ram1_addr_w, ctrl_ram2_addr_w;	// simulation-cycle static elements
	
	RAM_ADDR_TYPE ram1_addr_w, ram2_addr_w;  
	logic1 buf1_en_w, buf2_en_w, resbuf_en_w;
	logic1 ram1_wre_w,ctrl_ram2_wre_w;
	
	
	ctrl_unit(
	
		// to do
		
	);
	
	ram1_wre_w.sig = (ext_ctrl_i->sig) ? memi_wre_i->sig : 0;
	ram1_addr_w.sig = (ext_ctrl_i->sig) ? memi_addr_i->sig : ctrl_ram1_addr_w.sig;
	ram2_addr_w.sig = (ext_ctrl_i->sig) ? memo_addr_i->sig : ctrl_ram2_addr_w.sig;
	
	ram(	// RAM1 interface
	
		// to do
		
	);
	
	
	// to do
	
	
	ram(	// RAM2 interface
	
		// to do
		
	);


	// to do 
	
}






