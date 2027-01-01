

//A few simple projects generating patterns on the display 
//some of them regular and repeating and some of them random.

//See Local_subroutines.c fotr display intensity control

#define  Disp_L   8         //Also must be defined in Local_subroutines.c

//INCLUDE TEST plus ONE EXTRA RESOURCES SUBROUTINE 


#include "First_project_header.h"
#include "Local_subroutines.c"
#include "display_header.h"


int main (void)   
{unsigned char Port_1, Port_2, Port_3;

setup_HW;

String_to_PC_B("\r\nKey in two positive digits to be multiplied\r\n");

Port_1 = waitforkeypress_B() - '0';
Port_2 = waitforkeypress_B() - '0';

while(1){

Int_to_PC_B(Port_1);
Int_to_PC_B(Port_2);
/********Multiplication routine************************************/
Port_3 = 0;
{for (int m = 0; m <= 7; m++)
  if (Port_2 & (1 << m))Port_3 = Logic_Add(Port_3, (Port_1 << m));}
/*********************************************************************/
Int_to_PC_B(Port_3);
while(!(isCharavailable_B(1)))
display_horizontal (Port_1, Port_2,Port_3, 50); 
Port_2 = waitforkeypress_B() - '0';
Port_1 = Port_3;

newline_B();}

  SW_reset;}



/************************************************************************************/
  unsigned char Logic_Add(char Num_1, char Num_2){
unsigned char Result = 0;
char Carry = 0;
char A, B;

for (int m = 0; m <= 7; m++){
if (Num_1 & (1 << m)) A=1; else A=0;
if (Num_2 & (1 << m)) B=1; else B=0;

if (bit_sum (A, B, Carry))
Result |= (1 << m);
Carry = Carry_out(A, B, Carry);}

return Result;}



/*************************************************************************************/
char bit_sum (char A, char B, char Carry_in)
{return (A^B)^Carry_in;}

char Carry_out (char A, char B, char Carry_in)
{if (Carry_in)return (A|B);
else return (A&B);}

/*******************************************************************************************/  
