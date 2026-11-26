

#include "cmsis_os.h"                                           // CMSIS RTOS header file
#include "stdlib.h"
#include "tetris.h"
#include "PIN_LPC17xx.h"
#include "GPIO_LPC17xx.h"
#include "KBD.h"

unsigned int xlength;
unsigned int ylength;

//starting position of tetris block
unsigned int current_x = 100+6*10;
unsigned int current_y = 50;


/*----------------------------------------------------------------------------

 *      Sample threads

 *---------------------------------------------------------------------------*/
osMessageQId MyQueue;
osMessageQDef(MyQueue, 10, uint32_t);
osEvent status;
osStatus queuestatus;
void Thread1 (void const *argument); // thread function

void Thread2 (void const *argument); // thread function





osThreadId tid_Thread; // thread id

osThreadDef (Thread1, osPriorityNormal, 1, 0);                   // thread object



osThreadId tid2_Thread; // thread id

osThreadDef (Thread2, osPriorityNormal, 1, 0);                   // thread object



int Init_Thread (void) {

	
	MyQueue = osMessageCreate(osMessageQ(MyQueue),NULL);
	
  tid_Thread = osThreadCreate (osThread(Thread1), NULL);
  tid2_Thread = osThreadCreate (osThread(Thread2), NULL);

  if(!tid_Thread) return(-1);



  return(0);

}




//User Input thread
void Thread2 (void const *argument) {
	
	while(1){
		osMessagePut(MyQueue, KBD_get(), 0);
		
}
  }



//animation thread

void Thread1 (void const *argument) {
	unsigned int i;
	unsigned int j = 6;
	volatile uint32_t joystickstate;

	draw_Random_Shape(current_x,current_y,rand() % 3);

	while(1){
		
		//read from the queue
		status = osMessageGet(MyQueue,0);
		if (status.status == osEventMessage)
			joystickstate = status.value.v;



	switch(joystickstate){
		
		case KBD_LEFT:
			if (current_x<100){
				current_x = 100;
				j = 0;
			}
			else{
				current_x -= 10;
				j--;
				translation(current_x,current_y,0);
			}
			break;
			
		case KBD_RIGHT:
			
			if (current_x > 210) {
				current_x = 210;
				j = 11;
			}
			else{
				current_x +=10;
				j++;
				translation(current_x,current_y,1);
			}
			break;
			
		default:	
			translation(current_x,current_y,2);
			current_y+=10;
			i++;
	}
		
	
	// checking to see if block is at the end of the board
			if (game_array[i+1][j] == 1){
				game_array[i][j] = 1;
				osDelay(10000);
				i = 0;
				j = 6; // j=6 because 6 is the middle of the board
				
				current_x = 100+6*10;
				current_y = 50;
				draw_Random_Shape(current_x,current_y,rand() % 3);
						
				//clear the queue when the block reaches the bottom
				do
				{
						status = osMessageGet(MyQueue, 0);

				} while (status.status == osEventMessage);
						
			}
  
		
	
osDelay(1000);		
}
}






