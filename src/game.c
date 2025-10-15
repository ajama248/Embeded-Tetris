#include <stdint.h>   /* Declarations of uint_32 and the like */
#include <pic32mx.h>  /* Declarations of system-specific addresses etc */
#include "mipslab.h"  /* Declatations for these labs */
#include <stdbool.h>  
#include <stdlib.h>
#include <stdio.h>

// Block height and width, the same blocks that the tetrinos are made up of.
#define BH 4
#define BW 4

// x and y position for the first block in the tetrino.
double xpos1 = 125; //this is the left-most point of the piece
double ypos1 = 15;  //this is the top-most point of the piece

// x and y position for the second block in the tetrino.
double xpos2;
double ypos2;

// x and y position for the third block in the tetrino.
double xpos3;
double ypos3;

// x and y position for the fourth block in the tetrino.
double xpos4;
double ypos4;

uint8_t field[512] = {0}; //display field


//Vi säger att dessa är våra borders:
//5<x<120    
//5<y<25
//           [rad][kolumn] 
int blockinfo[22][6]={0}; // Holds information about the blocks positions.

// Decides which sort of tetrino thats going to be used. Is used in draw_tetrino().
int randomtetrino = 0;

// points won during the game and shown in the end.
int points = 0;  

bool gameover=false;


//Checks which button was pressed
volatile int getbtn(int btn) {
    int value = 0;
    switch (btn) {
        case 1:
            value = (PORTF)&2;
            break;
        case 2:
            value = ((PORTD>>5)&7) & 1;
            break;
        case 3:
            value = ((PORTD>>5)&7) & 2;
            break;
        case 4:
            value = ((PORTD>>5)&7) & 4;
            break;
        default:
            value = 0;
    }
    return value;
}

//checks if there is a block to the left of the current block
bool block_to_the_left(){
    int row1,column1,row2,column2,row3,column3,row4,column4;

    row1 = (int) xpos1/(BH+1);
    column1 = (int) ypos1/(BW+1);

    row2 = (int) xpos2/(BH+1);
    column2 = (int) ypos2/(BW+1);

    row3 = (int) xpos3/(BH+1);
    column3 = (int) ypos3/(BW+1);

    row4 = (int) xpos4/(BH+1);
    column4 = (int) ypos4/(BW+1);

    if(blockinfo[row1][column1-1]==1 || blockinfo[row2][column2-1]==1 || blockinfo[row3][column3-1]==1 || blockinfo[row4][column4-1]==1)
    {
        return true;
    }
    return false;

}

//checks if there is a block to the right of the current block
bool block_to_the_right(){
    int row1,column1,row2,column2,row3,column3,row4,column4;

    row1 = (int) xpos1/(BH+1);
    column1 = (int) ypos1/(BW+1);

    row2 = (int) xpos2/(BH+1);
    column2 = (int) ypos2/(BW+1);

    row3 = (int) xpos3/(BH+1);
    column3 = (int) ypos3/(BW+1);

    row4 = (int) xpos4/(BH+1);
    column4 = (int) ypos4/(BW+1);

    if(blockinfo[row1][column1+1]==1 || blockinfo[row2][column2+1]==1 || blockinfo[row3][column3+1]==1 || blockinfo[row4][column4+1]==1)
    {
        return true;
    }
    return false;

}

//move piece
void move_piece() {
    //move down
    if(getbtn(4)) {
        if(xpos1>=0 && xpos2>=0 && xpos3>=0 && xpos4>=0 )
            xpos1 -= (BW+1);
            xpos2 -= (BW+1);
            xpos3 -= (BW+1);
            xpos4 -= (BW+1);
            
    }

    //if there is a block to the left or if you are at the boarder you cant move in this direction
    if(block_to_the_left()==false){
    //move left
      if(getbtn(2)) {
          if(ypos1 > 5 && ypos2 > 5 && ypos3 > 5 && ypos4 > 5){
              ypos1 -= (BH+1);
              ypos2 -= (BH+1);
              ypos3 -= (BH+1);
              ypos4 -= (BH+1);
            }
        }
    }

    //if there is a block to the right or if you are at the boarder you cant move in this direction
    if(block_to_the_right()==false){
    //move right
      if(getbtn(3)) {
        if(ypos1 <= (25-BH) && ypos2 <= (25-BH) && ypos3 <= (25-BH) && ypos4 <= (25-BH)){
            ypos1 += (BH+1);
            ypos2 += (BH+1);
            ypos3 += (BH+1);
            ypos4 += (BH+1);
        }
      }
    }
}

// clears the display.
void clear() {
    int i;
    for(i = 0; i < sizeof(field); i++) {
        field[i] = 0;
    }
}

//clear all saved blocks
void clear_blockinfo() {
    int i,j;
    for (i = 0; i < 22; i++) {
        for (j = 0; j < 6; j++) {
            blockinfo[i][j] = 0;
        }
    }
}

//draw one of the seven shapes that all consist of 4 blocks each.
void draw_tetrino(int c)
{
    switch (c){
        case 1: // draws stick
            xpos2 = xpos1 - BH - 1;
            ypos2 = ypos1;

            xpos3 = xpos1 - BH * 2 - 2;
            ypos3 = ypos1;

            xpos4 = xpos1 + BH + 1;
            ypos4 = ypos1;
            draw_block(xpos1, ypos1, BH, BW, field);
            draw_block(xpos2, ypos2, BH, BW, field);
            draw_block(xpos3, ypos3, BH, BW, field);
            draw_block(xpos4, ypos4, BH, BW, field);
            break;

        case 2: // draws rectangle
            xpos2 = xpos1 + BH + 1;
            ypos2 = ypos1;

            xpos3 = xpos1;
            ypos3 = ypos1 + BW + 1;

            xpos4 = xpos1 + BH + 1;
            ypos4 = ypos1 + BW + 1;
            draw_block(xpos1, ypos1, BH, BW, field);
            draw_block(xpos2, ypos2, BH, BW, field);
            draw_block(xpos3, ypos3, BH, BW, field);
            draw_block(xpos4, ypos4, BH, BW, field);
            break;

        case 3: // draws L
            xpos2 = xpos1;
            ypos2 = ypos1 + BW + 1;

            xpos3 = xpos1;
            ypos3 = ypos1 + BW * 2 + 2;

            xpos4 = xpos1 + BH + 1;
            ypos4 = ypos1;
            draw_block(xpos1, ypos1, BH, BW, field);
            draw_block(xpos2, ypos2, BH, BW, field);
            draw_block(xpos3, ypos3, BH, BW, field);
            draw_block(xpos4, ypos4, BH, BW, field);
            break;

        case 4: // draws mirrored L
            xpos2 = xpos1;
            ypos2 = ypos1 + BW + 1;

            xpos3 = xpos1;
            ypos3 = ypos1 + BW * 2 + 2;

            xpos4 = xpos1 + BH + 1;
            ypos4 = ypos1 + BW * 2 + 2;
            draw_block(xpos1, ypos1, BH, BW, field);
            draw_block(xpos2, ypos2, BH, BW, field);
            draw_block(xpos3, ypos3, BH, BW, field);
            draw_block(xpos4, ypos4, BH, BW, field);
            break;

        case 5: // draws Z
            xpos2 = xpos1 + BW + 1;
            ypos2 = ypos1 + BH + 1;

            xpos3 = xpos1;
            ypos3 = ypos1 + BH + 1;

            xpos4 = xpos1 - BW - 1;
            ypos4 = ypos1;
            draw_block(xpos1, ypos1, BH, BW, field);
            draw_block(xpos2, ypos2, BH, BW, field);
            draw_block(xpos3, ypos3, BH, BW, field);
            draw_block(xpos4, ypos4, BH, BW, field);
            break;

        case 6: // draws mirrored Z
            xpos2 = xpos1 + BW + 1;
            ypos2 = ypos1;

            xpos3 = xpos1;
            ypos3 = ypos1 + BH + 1;

            xpos4 = xpos1 - BW - 1;
            ypos4 = ypos1 + BH + 1;
            draw_block(xpos1, ypos1, BH, BW, field);
            draw_block(xpos2, ypos2, BH, BW, field);
            draw_block(xpos3, ypos3, BH, BW, field);
            draw_block(xpos4, ypos4, BH, BW, field);
            break;

        default: // draws T
            xpos2 = xpos1 + BW + 1;
            ypos2 = ypos1;

            xpos3 = xpos1;
            ypos3 = ypos1 + BH + 1;

            xpos4 = xpos1 - BW - 1;
            ypos4 = ypos1;
            draw_block(xpos1, ypos1, BH, BW, field);
            draw_block(xpos2, ypos2, BH, BW, field);
            draw_block(xpos3, ypos3, BH, BW, field);
            draw_block(xpos4, ypos4, BH, BW, field);
    }
}

// Redraws the blocks at the bottom that were there before the display was cleared.
void check_blocks(){
    int i,j;

    for(i=1;i<22;i++){
        for(j=1; j<6;j++){
            if(blockinfo[i][j]==1){
                draw_block(i*BH+i,j*BW+j,BH,BW,field);
            }
        }
    }
}

// sparar blocken i en tetrino i en specifik position.
void add_block(double x, double y){
      int row,column;

      row = (int) x/(BH+1);
      column = (int) y/(BW+1);

      blockinfo[row][column]=1;
}

// Acts like gravity on the tetrinos.
void gravity(){
   xpos1 -= (BH+1);
   xpos2 -= (BH+1);
   xpos3 -= (BH+1);
   xpos4 -= (BH+1); 
}


void clear_rows(int row){
    int j;
     
    //nollställ rad
    for(j=1;j<6;j++){  
         blockinfo[row][j]=0;
    }
      
    //flytta ner resten av blocken
    int i,r;
    for(r=row+1;r<22;r++){
        for(i=1;i<6;i++){
            if(blockinfo[r][i]==1 && r>1){
                blockinfo[r][i]=0;
                blockinfo[r-1][i]=1;   
            }
        }
    }
}

void check_ifrowisfull(){

    int i,j;
    for(i=1;i<22;i++){
       int count=0;
       for(j=1;j<6;j++){
           
           //kolla om raden är full
           //om ja kör clear_rows
           if(blockinfo[i][j]==1){
               count++;
               if(count==5){
                   clear_rows(i);
                   points += 500;
                }
            }
           //row is full
        }
    }
}

// Changes the value of randomtetrino that decides the next tetrino shape.
void pick_tetrino_shape(){
    if(randomtetrino==6){
        randomtetrino=0;
      }
        randomtetrino++;
}

// Checks if tetrino has collided with the bottom floor or blocks on the bottom.
void check_collision(){

    int row1,column1,row2,column2,row3,column3,row4,column4;

    row1 = (int) xpos1/(BH+1);
    column1 = (int) ypos1/(BW+1);

    row2 = (int) xpos2/(BH+1);
    column2 = (int) ypos2/(BW+1);

    row3 = (int) xpos3/(BH+1);
    column3 = (int) ypos3/(BW+1);

    row4 = (int) xpos4/(BH+1);
    column4 = (int) ypos4/(BW+1);

    // check if it has collided with the bottom of the display, if yes add blocks of the tetrino to the field array aka disp.
    if (xpos1 == 5 || xpos2 == 5 || xpos3 == 5 || xpos4 == 5){
        add_block(xpos1, ypos1);
        add_block(xpos2, ypos2);
        add_block(xpos3, ypos3);
        add_block(xpos4, ypos4);
        pick_tetrino_shape();
        xpos1 = 105;
        ypos1 = 15;
        points += 100;
    }

    // if there is a block beneath then they have colldied so add blocks of the tetrino to the field array aka disp.
    else if(blockinfo[row1-1][column1]==1 || blockinfo[row2-1][column2]==1 || blockinfo[row3-1][column3]==1 || blockinfo[row4-1][column4]==1){
         add_block(xpos1,ypos1);
         add_block(xpos2,ypos2);
         add_block(xpos3,ypos3);
         add_block(xpos4,ypos4);
         pick_tetrino_shape();
         xpos1=105;
         ypos1=15;
         points += 100;
    }
    check_ifrowisfull();
}

// checks if any blocks have reached the top of the display, if yes then the game is over.
void game_over(){
    int i, c;
    for (i = 1; i < 6; i++){
        if (blockinfo[20][i] == 1){
            gameover = true;
        }
    }
}

// starts the game.
void play(){
    
    points = 0;
    randomtetrino = 0;
    clear_blockinfo();
    while(gameover==false){
        
        draw_tetrino(randomtetrino);
        
        check_blocks();
		display_field(field);
        delay(1000);
        gravity();
        
		move_piece();
        check_collision();
        
        clear();
        game_over();
	}
    clear();
    display_field(field);
    display_string(1, "SCORE:");
    display_string(2, itoaconv(points));
    display_update();
    
    while(1){ // if any button is pressed it restarts the game.
        if (getbtn(1) || getbtn(2) || getbtn(3) || getbtn(4)) {
            clear();
            clear_blockinfo();
            gameover=false;
            play();
        }
    }
}