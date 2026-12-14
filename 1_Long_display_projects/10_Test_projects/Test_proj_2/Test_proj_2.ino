
#include "Header_file.h"
#include "Local_subroutines.c"
#include "display_header.h"


int main (void){

unsigned int Port_1, Port_2;

setup_HW;

if(power_on_reset == 1){
  clear_resets;
while(1){
Port_1 = 1;
  Port_2 = 1;
for(int m = 0; m < 16; m++){
display_binary (Port_1, Port_2, 5); 
Port_1 = Port_1 << 1;
Port_2 = Port_2 << 1; 
  }}}

if (!(watch_dog_reset))
String_to_PC_B("\r\nAK to check reset source\r\n");
else String_to_PC_B("AK \r\n");
  waitforkeypress_B();
  if (just_programmed)     {String_to_PC_B("Just programmed\r\n");  watch_dog_reset = 0;}
  if(r_prompt == 1)         String_to_PC_B("r_prompt = 1\r\n"); else String_to_PC_B("r_prompt = 0\r\n");
  if(power_on_reset)   String_to_PC_B("power_on_reset = 1\r\n");  else String_to_PC_B("power_on_reset = 0\r\n");
  if( watch_dog_reset == 1) String_to_PC_B("watch_dog_reset = 1\r\n"); else String_to_PC_B("watch_dog_reset = 0\r\n");
  clear_resets;

String_to_PC_B("AK \r\n");
  
waitforkeypress_B();
  if (just_programmed)      String_to_PC_B("Just programmed\r\n");
  if(r_prompt == 1)         String_to_PC_B("r_prompt = 1\r\n");   else String_to_PC_B("r_prompt = 0\r\n");
  if(power_on_reset == 1)   String_to_PC_B("power_on_reset = 1\r\n");   else String_to_PC_B("power_on_reset = 0\r\n");
  if( watch_dog_reset == 1) String_to_PC_B("watch_dog_reset = 1\r\n");  else String_to_PC_B("watch_dog_reset = 0\r\n");
  //waitforkeypress_B();
SW_reset;}
