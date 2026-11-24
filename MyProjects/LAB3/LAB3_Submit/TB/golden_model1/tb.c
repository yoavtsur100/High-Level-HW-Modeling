#include <stdio.h>
#include "header/generic.h"
#include "lib/logic_type.h"
#include "lib/sim.h"
#include "source/top.c"

#define CLK_HALF_PERIOD 1
#define CLK_PERIOD 2
#define RST_DURATION 2*CLK_PERIOD


const char* list_file_path = "C:\\Users\\yoavt\\High-Level HW Modeling\\MyProjects\\LAB3\\output\\list.txt";
const char* ramin_file_path = "C:\\Users\\yoavt\\High-Level HW Modeling\\MyProjects\\LAB3\\input\\im32x32_i.txt";
const char* ramout_file_path = "C:\\Users\\yoavt\\High-Level HW Modeling\\MyProjects\\LAB3\\output\\im32x32_o.txt";


int main() {

	FILE* flist_ptr = NULL;
	FILE* framin_ptr = NULL;


	if (!(flist_ptr = fopen(list_file_path, "w"))) {
		perror("Error! can't open file \n");
		return 1;
	}
	
	if (!(framin_ptr = fopen(ramin_file_path, "r"))) {
		perror("Error! can't open file \n");
		return 1;
	}
	
    //================================================================================================
    //                          Test-Bench declaration and initialization part
    //================================================================================================
	uint32_t clk_cycle;
	RAM_WORD_TYPE im32x32_i[IMAGE_SIZE], im32x32_o[IMAGE_SIZE];

	logic1 						rst_i, clk_i;
	RAM_DATA_TYPE			memi_data_wr_i;
	RAM_ADDR_TYPE			memi_addr_i;
	logic1						memi_wre_i;
	RAM_ADDR_TYPE			memo_addr_i;
	logic1						ext_ctrl_i;
	RAM_DATA_TYPE    	memo_data_rd_o;
	logic1						done_o;

    
    char* tb_signame[TB_SIG_NUM] = 
    {
      "clk_cycle",
      "rst_i",
      "memi_data_wr_i",
      "memi_addr_i",
      "memi_wre_i",
			"memo_addr_i",
      "ext_ctrl_i",
			"memo_data_rd_o",
			"done_o"
    };

    
    int64_t tb_sig[TB_SIG_NUM][6] = 
    {
      {0, BIT, DEC_FORMAT},								// clk_cycle 
      {0, BIT, BIN_FORMAT},								// rst_i
      {0, RAM_DATA_WIDTH, HEX_FORMAT},		// memi_data_wr_i
      {0, RAM_ADDR_WIDTH, HEX_FORMAT},		// memi_addr_i
      {0, BIT, BIN_FORMAT},								// memi_wre_i
      {0, RAM_ADDR_WIDTH, HEX_FORMAT},		// memo_addr_i
      {0, BIT, BIN_FORMAT},								// ext_ctrl_i
			{0, RAM_DATA_WIDTH, HEX_FORMAT},		// memo_data_rd_o
			{0, BIT, BIN_FORMAT}								// done_o
    };
    //===============================================================================================
    //                              Test-Bench body part
    //===============================================================================================
    sim_init(tb_sig, tb_signame, TB_SIG_NUM);         // Initialization of the signal value printing format width
    sim_circuit_io_names(tb_sig, tb_signame, TB_SIG_NUM, flist_ptr);
		
		
		if(!sim_print_file2ram(framin_ptr, im32x32_i, IMAGE_SIZE, 16, 2)) 
			fclose(framin_ptr);
		else{
			perror("Error! can't read the file content \n");
			return 1;
		}
			
		
    uint8_t done_flag = 0, stop_sim_flag = 0;
    for(
			rst_i.sig = 1, clk_cycle = 1, ext_ctrl_i.sig=1, memi_addr_i.sig = 0, memi_wre_i.sig = 1, memo_addr_i.sig = 0;
			;	// infinite loop
			clk_cycle += CLK_PERIOD
		){
			clk_i.sig = clk_cycle & 1;    // masking for clk_i edge detection

    	if(done_flag == 0 && ext_ctrl_i.sig)
    		memi_data_wr_i.sig = im32x32_i[memi_addr_i.sig];
    		

      top(
        &rst_i, 
        &clk_i,
        &memi_data_wr_i,
        &memi_addr_i,
        &memi_wre_i,
				&memo_addr_i,
        &ext_ctrl_i,
				&memo_data_rd_o,
				&done_o
      );


			if(done_flag && ext_ctrl_i.sig){
				im32x32_o[memo_addr_i.sig] = memo_data_rd_o.sig;
				
				if(memo_addr_i.sig == IMAGE_SIZE-1){	// RAM2 is fully read out to an output image
					ext_ctrl_i.sig=0;
					memo_addr_i.sig = 0;
					rst_i.sig = 1;
					stop_sim_flag = 1;
				}
				else memo_addr_i.sig++;
			}


      {
				int k=0;
				tb_sig[k++][0] = clk_cycle >> 1;
				tb_sig[k++][0] = rst_i.sig;
				tb_sig[k++][0] = memi_data_wr_i.sig;
				tb_sig[k++][0] = memi_addr_i.sig;
				tb_sig[k++][0] = memi_wre_i.sig;
				tb_sig[k++][0] = memo_addr_i.sig;
				tb_sig[k++][0] = ext_ctrl_i.sig;
				tb_sig[k++][0] = memo_data_rd_o.sig;
				tb_sig[k++][0] = done_o.sig;
      }

    	if(done_o.sig == 1) {
    		done_flag = 1;
    		ext_ctrl_i.sig = 1;
    		memo_addr_i.sig = 0;
    	}

    	if(!done_flag && memi_addr_i.sig == IMAGE_SIZE-1 && ext_ctrl_i.sig){	// RAM1 is full of a new image
    		ext_ctrl_i.sig=0;
    		memi_wre_i.sig = 0;
    		memi_addr_i.sig = 0;
    		rst_i.sig = 0;
    	}
    	else if(!done_flag && ext_ctrl_i.sig) memi_addr_i.sig++;
    	    		    		    	    				
      sim_circuit_io_list(tb_sig, TB_SIG_NUM, flist_ptr);
			
			if(stop_sim_flag)
				break;		// stop simulation
    }
		
		sim_print_ram2file(im32x32_o, IMAGE_SIZE, 16, 2, ramout_file_path, 32);
	//===============================================================================================
	//                              End of the Test-Bench body part
	//===============================================================================================
	fclose(flist_ptr);

# if CONSOLE_PRINT_EN == 1
	getchar(); // hold the console screen on
#endif
    return 0;

}

