/*----------------------------------------------------------------------------
 * CMSIS-RTOS 'main' function template
 *---------------------------------------------------------------------------*/

#define osObjectsPublic                     // define objects in main module
#include "osObjects.h"                      // RTOS object definitions
#include <LPC17xx.H>                    /* NXP LPC17xx definitions            */
#include "string.h"
#include "GLCD.h"
#include "LED.h"
#include "tetris.h"
#include "cmsis_os.h"
#include "PIN_LPC17xx.h"
#include "GPIO_LPC17xx.h"
#include <stdio.h>
#include "KBD.h"
#include <stdlib.h>
#define horizlines 19
#define vertlines 11
#define spacing 10

extern int Init_Thread (void);


/*
 * main: initialize and start the system
 */

	
	
int main (void) {
	
	draw_Board(19,11,10); // draw the initial tetis board
	//create the queue for storing the data value of each thread
	
	KBD_Init();

	SystemCoreClockUpdate();
	osKernelInitialize ();                    // initialize CMSIS-RTOS

	Init_Thread ();

for(;;)
  osKernelStart ();                         // start thread execution 
 // translation(100+6*spacing, 50 ,spacing,spacing,2); //move pixel down

	osDelay(osWaitForever);

}

