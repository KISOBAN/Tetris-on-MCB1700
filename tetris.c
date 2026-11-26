#include <LPC17xx.H>                    /* NXP LPC17xx definitions            */
#include "string.h"
#include "GLCD.h"
#include "LED.h"
#include "tetris.h"

unsigned int i;
unsigned int j;



//Boundaries of the tetris board



void draw_Board(int horizlines, int vertlines, int spacing){ // number of horizontal lines is 19 number of vertical lines is 11
	LED_Init ();
  GLCD_Init();

//----------------------- Board Layout ---------------------------------
  GLCD_Clear  (White);
	GLCD_DisplayString(0,162, 1, "Welcome to Tetris");

	for (i=0;i<horizlines; i++){
		GLCD_Draw_Horizontal_Line(100,i*spacing+50,110);
	}
	
	for (i=0;i<vertlines+1; i++){   // the middle of the board is at the 6th vertical line
		GLCD_Draw_Vertical_Line(100+i*spacing,50,200);
	}
//-----------------------------------------------------------------------
	
		
}


void draw_Random_Shape(int x,int y, int color){ // x is the horizontal position and y is the vertical, color refers to 0-4 which are randomized

	switch(color){
		case 0:
			current_color = Red;
			GLCD_SetTextColor(Red);
			xlength = 3*10;
			ylength = 10;
			break;
		case 1:
				current_color = Blue;
				GLCD_SetTextColor(Blue);
				current_color = Blue;
				xlength = 4*10;
				ylength = 10;
				break;
		case 2:
				current_color = Cyan;
				GLCD_SetTextColor(Cyan);
				xlength = 2*10;
				ylength = 2*10;
				break;
		default:
			break;
	}			


	for (i=x;i<x+xlength;i++){
		for (j=y;j<y+ylength;j++)
			GLCD_PutPixel(i,j);
		
	}
	
}


//translate a whole tetris block by 1 unit (10 pixels)
void translation(int x, int y, int direction){ // direction = 0 - left, direction = 1 - right, direction = 2 - down
	
	switch(current_color){
		case Red:
			xlength = 3*10;
			ylength = 10;
			break;
		case Blue:
			xlength = 4*10;
			ylength = 1*10;
			break;
		case Cyan:
			xlength = 2*10;
			ylength = 2*10;
			break;
	}
		
		if((x+xlength > xborder_right) || (x < xborder_left))
			return;
		
	for (i=x;i<x+xlength;i++){
		for (j=y;j<y+ylength;j++){
			
		// Checking if the pixel is a border pixel
			if ( (i%10 == 0) || (j%10 == 0) ){
				GLCD_SetTextColor(Black);
				GLCD_PutPixel(i,j);
			}
			// Checking if the pixel is a border pixel

			else{
			GLCD_SetTextColor(White); //clear the current pixel position
			GLCD_PutPixel(i,j);
			}
			
			
			
			GLCD_SetTextColor(current_color);
			
			switch(direction){
				case 0:  // shift left
					GLCD_PutPixel(i-10,j);
					break;
				case 1:  // shift right
					GLCD_PutPixel(i+10,j);
					break;
				default:  // shift down
					GLCD_PutPixel(i,j+10);
					break;
				
			}
			
		}
	}
}


//rotate a tetris block by 90 degrees around a pivot point (midpoint of shape)

void rotation(int x, int y, int xlength, int ylength, int direction){ // direction - 0 : 90 degree clockwise,  direction - 1 : 90 degree counter-clockwise
	int cx = xlength/2 ;
	int cy = ylength/2 ;
	
	for (i=0;i<xlength;i++){
		for (j=0;j<ylength;j++){
				
			//if border pixel
			if ( ((i+x)%10 == 0) || ((j+x)%10 == 0) ){
				GLCD_SetTextColor(Black);
				GLCD_PutPixel(i,j);
			}
			
			GLCD_SetTextColor(White); //clear the current pixel position
		  GLCD_PutPixel(i+x,j+y);

			//clockwise 90 degree
			GLCD_SetTextColor(Red);
			if (direction)
			GLCD_PutPixel(cy-(j-cy)+x, cx+(i-cx)+y);
			
			//counter-clockwise 90 degree
			else
			GLCD_PutPixel(cy+(j-cy)+x, cx-(i-cx)+y);
				
		}
	}
}

//clears 1 row of a tetris board if filled
void clear_row(int rownumber){
	
	for (i = 0;i<11;i++)
		game_array[rownumber][i] = 0;
	
		
			//paints all the pixels of that row white
	for (i = xborder_left ;i<xborder_right;i++){
		for(j = ytop + 10*rownumber; j<10;j++){
			GLCD_SetTextColor(White);
			GLCD_PutPixel(i,j);
			
			
				//checks border pixel
				if ( ((i)%10 == 0) || ((j)%10 == 0) ){
				GLCD_SetTextColor(Black);
				GLCD_PutPixel(i,j);
			}
			
	}
	}
	
}


//returns the row number which is to be cleared
int check_rows(){
	
	for(i = 0;i<19;i++){
		
		for (j = 0;j<11;j++){
			
			if (!game_array[i][j]){
				i++;
				j = 0;
			}
		
		}
		if (j == 10)
			clear_row(i);
	}
	return i;
}


