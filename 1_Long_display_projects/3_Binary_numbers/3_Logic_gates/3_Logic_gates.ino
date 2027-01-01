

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
char comp;
char BWop;                                                                   //bit wise operation and complement (i.e. swap ones and zeros)

setup_HW;

if(watch_dog_reset==0)
{
String_to_PC_B("\r\n    Examining the operation of the\r\n\
    OR, XOR, NAND functions and their complements. (AK to continue)\r\n");
    waitforkeypress_B();
    
    String_to_PC_B("\r\n   Select OP ('x' to change it):\
\r\n  |   for   OR\
\r\n  ^   for   XOR\
\r\n  &   for   AND\
\r\n  ~|    for   NOR\
\r\n  ~^    for   NXOR\
\r\n  ~&    for   NAND\
\r\n\r\n");  }                                                    //Arduino compiler does not see this bracket

else    
String_to_PC_B("Again\r\n");   

clear_resets;

BWop = waitforkeypress_B(); 
if (BWop == '~') 
{Char_to_PC_B('N');comp = 1; BWop = waitforkeypress_B();}else comp = 0;                    //detect complement operator
if ((BWop != '|') && (BWop != '^') && (BWop != '&'))
SW_reset;                                                                    //reset if duff char was sent 

switch(BWop){
  case '|': String_to_PC_B("OR\t"); break;
  case '^': String_to_PC_B("XOR\t"); break;
  case '&': String_to_PC_B("AND\t"); break;}

do{
Port_1 = PRN_8bit_GEN();
Port_2 = PRN_8bit_GEN();                          //Second random number
Port_3 =  Op(Port_1 , Port_2, comp, BWop);                         //Process the numbers
while(!(isCharavailable_B(1)))
display_horizontal (Port_1, Port_2, Port_3, 50);}
while (waitforkeypress_B() !='x');                                      //Press 'x' to escape    

 SW_reset;}



/************************************************************************************/
 unsigned char Op(unsigned char A, unsigned char B, char comp, char BWOp)
{char result=0;
switch (BWOp){
case '|': result = A | B; break;
case '^': result = A ^ B; break;
case '&': result = A & B; break;}
if (comp == 1) result = ~result;
return result;}



/************************************************************************************/
