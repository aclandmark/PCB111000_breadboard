

//A few simple projects generating patterns on the display 
//some of them regular and repeating and some of them random.

//See Local_subroutines.c fotr display intensity control

#define  Disp_L   8         //Also must be defined in Local_subroutines.c

//INCLUDE TEST plus ONE EXTRA RESOURCES SUBROUTINE 


#include "First_project_header.h"
#include "Local_subroutines.c"
#include "display_header.h"

#define NSL 9
//NSL Number String Length

int main (void)   
{int Port_1, Port_2, Port_3;
char num_string[NSL];
setup_HW;

if (!(watch_dog_reset))
String_to_PC_B("\r\nEnter two positive numbers to be added");

else String_to_PC_B("\r\nAgain");

clear_resets;

Port_1 = Signed_Int_from_PC_B(num_string, NSL);
Port_2 = Signed_Int_from_PC_B(num_string, NSL);

Port_3 = Port_1 + Port_2;
if (Port_2 < 0) Port_2 *= (-1);

while(!(isCharavailable_B(1)))
display_horizontal (Port_1, Port_2,Port_3, 50); 

Char_from_PC_B();

  SW_reset;}


  

//*********************************************************  
