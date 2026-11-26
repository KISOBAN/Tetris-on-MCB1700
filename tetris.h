#include <LPC17xx.H>                    /* NXP LPC17xx definitions            */
#include "string.h"
#include "stdio.h"
#include "GLCD.h"
#include "LED.h"

static uint16_t current_color;

extern unsigned int xlength;
extern unsigned int ylength;
extern unsigned int current_x;
extern unsigned int current_y;

static const unsigned int xborder_right = 210;
static const unsigned int xborder_left = 100;
static const unsigned int ytop = 50;
static const unsigned int ybotton = 50+110;


static unsigned int game_array[19][11] = {
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{0,0,0,0,0,0,0,0,0,0,0},
													{1,1,1,1,1,1,1,1,1,1,1},
												};

												
void draw_Board(int horizlines, int vertlines, int spacing);

void draw_Random_Shape(int x,int y,int color); // x is the length and y is the width

void translation(int x, int y, int direction);

void rotation(int x, int y, int xlength, int ylength, int direction);

void clear_row(int rownumber);
												
int check_rows();
												