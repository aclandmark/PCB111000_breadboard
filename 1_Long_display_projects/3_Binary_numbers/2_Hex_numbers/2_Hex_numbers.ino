

//INCLUDE TEST plus ONE EXTRA RESOURCES SUBROUTINE 


#include "First_project_header.h"
#include "Local_subroutines.c"
#include "display_header.h"

#define NSL 9
//NSL is Num String Length

int main (void)         
{int Port_1, Port_2, Port_3, Port_4;
char num_string[NSL];
char op;
setup_HW;

String_to_PC_B("Enter Hex number\r\n\
i.e. digit 1 to F but not zero\r\n\
and op (plus, minus, multiply or divide) ");

Port_1 = Hex_from_KBD();

newline_B();
Hex_and_Int_to_PC_B (16,Port_1); Char_to_PC_B(' ');
Hex_and_Int_to_PC_B (10,Port_1);
newline_B();

while(!(isCharavailable_B(1)))
display_binary (Port_1, 0, 10); 

while(1){
op = Char_from_PC_B();
if(op != 'z')Port_2 = Hex_from_KBD();
Port_3 = Port_1;

switch (op){
case '+': Port_1 = Port_1 + Port_2; break;  
case '-': Port_1 = Port_1 - Port_2; break; 
case '*': Port_1 = Port_1 * Port_2; break;
case '/': Port_1 = Port_1 / Port_2; break;
case 'z': Port_1 = Port_1 * (-1);break;
default: op = 'X'; break;}

if(op == 'X'){String_to_PC_B("??\r\n");
  while(!(isCharavailable_B(1)))
display_binary (Port_1, Port_4, 10);
continue;}


if(op == 'z'){Hex_and_Int_to_PC_B (16,Port_1);
Char_to_PC_B(' ');Hex_and_Int_to_PC_B (10,Port_1);}

if((Port_3 != Port_1)&& (op != 'z'))
{Hex_and_Int_to_PC_B (16,Port_3); Char_to_PC_B(' ');
Hex_and_Int_to_PC_B (10,Port_3); String_to_PC_B("  ");

Char_to_PC_B(op);Hex_and_Int_to_PC_B (16,Port_2);
String_to_PC_B("  ");

Hex_and_Int_to_PC_B (16,Port_1); Char_to_PC_B(' ');
Hex_and_Int_to_PC_B (10,Port_1); }

else {if((op != 'z') && (Port_1))String_to_PC_B("Overflow");
else if(op != 'z')Char_to_PC_B('0');}

newline_B();  

Port_4 = Port_3;

while(!(isCharavailable_B(1)))
display_binary (Port_1, Port_3, 10); }

SW_reset;}


  
