#ifndef GENERIC_H
#define GENERIC_H
#define CONSOLE_PRINT_EN 0	// if console printing is needed (in addition to list file) write 1 else write 0

/*******************************************************************************
                  Generic constants of the Testbench
*******************************************************************************/
#define IMAGE_ROWS 32
#define IMAGE_COLS 32
#define IMAGE_SIZE IMAGE_ROWS*IMAGE_COLS

#define TB_SIG_NUM		9            		// the total testbench signals number
/*******************************************************************************
                   Generic constants of the Top-level module 
*******************************************************************************/
#define RAM_ADDR_TYPE       logic10
#define RAM_ADDR_WIDTH      10
#define RAM_WORD_TYPE      	uint16_t
#define RAM_DATA_TYPE      	logic16
#define RAM_DATA_WIDTH      16
#define MEM_DEPTH       	  1024

#define TOP_RST       			logic16_rst
#define TOP_SYNC       			logic16_sync

#define BIT 								1

#endif // GENERIC_H
