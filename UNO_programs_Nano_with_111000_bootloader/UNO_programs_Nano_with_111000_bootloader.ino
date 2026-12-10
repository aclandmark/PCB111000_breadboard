



#include "UNO_AVR_programmer.h"
#define Version "UNO_programmes_328/PB running on a Nano pcb\r\n" 

int main (void){ 

setup_328_HW;                                                         //Reduces clock to 8MHz"

Reset_L;                                                              //Put target in reset state to dissable UART

while(1){
do{sendString("s  ");} 
while((isCharavailable(255) == 0));                                   //User prompt 
if(receiveChar() == 's')break;}
sendString("\r\n");

Atmel_powerup_and_target_detect;                                      //Leave target in programming mode                              


sendString(" detected.");
//if(sig_byte_2 == 0x95)sendString(" Device clocked using 16MHz resonator");
//if(sig_byte_2 == 0x94)sendString(" Device clocked using 8MHz internal RC clock");

sendString("\r\n\r\nTo program flash:  press -P- for bootloader or \
-p-  for other routines,\r\n\
Press -r- to run target program or -Q- to read flash or -d- to delete EEPROM\r\n");

while(1){
op_code = waitforkeypress();
switch (op_code){

case 'r':                                //Wait for UNO reset
sendString("Set BR to 57600 then press AK\r\n");
USART_init(0,16);
waitforkeypress();
Exit_programming_mode; break;


case 'd':                                                             //Delete contents of the EEPROM
sendString("\r\nReset EEPROM! D or AOK to escape");                   //but leave cal data.
newline();
if(waitforkeypress() == 'D'){
sendString("5 sec wait");
for (int m = 0; m <= EE_top; m++)  
{Read_write_mem('I', m, 0xFF);}                                       //Write 0xFF to all EEPROM loactions bar the top 3
sendString(" Done. \r\nPress D to delete system bytes or AOK\r\n");
if(waitforkeypress() == 'D')
{for (int m = EE_top+1; m < EE_size; m++)Read_write_mem('I', m, 0xFF);}
}
SW_reset;break;

case 'x': SW_reset; break;
default: break;} 

if ((op_code == 'p')||(op_code == 'P') ||(op_code == 'Q')) break;} 
if(op_code != 'Q'){
sendString("Send hex file (or x to escape).\r\n");
Program_Flash_Hex();}
Verify_Flash_Hex();

sendString("\r\nProgrammming completed\r\n");
cli();
sendString (Version);
newline();

Read_write_mem('I', EE_size - 4, 0xF3);         //PRN                      //Initialise EEP locations for PRN use
Timer_T0_10mS_delay_x_m(1);

Read_write_mem('I', EE_size - 5, 0x3F);         //PRN                      //Initialise EEP locations for PRN use
Timer_T0_10mS_delay_x_m(1);

Read_write_mem('I', EE_size - 6, 0xFF);       //Reset monitor
Timer_T0_10mS_delay_x_m(1);

Read_write_mem('I', EE_size - 7, sig_byte_2);     //Sig_byte_2 0x3FA
Timer_T0_10mS_delay_x_m(1);

Read_write_mem('I', EE_size - 8, sig_byte_3);   //Sig_byte_3 0x3F9
Timer_T0_10mS_delay_x_m(1);       

Read_write_mem('I', EE_size - 9, Fuse_Ex);      //Fuse_Ex 0x3F8
Timer_T0_10mS_delay_x_m(1);
Read_write_mem('I', EE_size - 0xA, Fuse_H);       //Fuse_H 0x3F7
Timer_T0_10mS_delay_x_m(1);
Read_write_mem('I', EE_size - 0xB, Fuse_L);     //Fuse_L 0x3F6
Timer_T0_10mS_delay_x_m(1);
Read_write_mem('I', EE_size - 0xC, Lock);       //Lock   0x3F5
Timer_T0_10mS_delay_x_m(1);

sendString("\r\nSet BR to 57600 then press AK\r\n");
USART_init(0,16);
waitforkeypress();
{Exit_programming_mode; }                                               //Wait for UNO reset
Timer_T0_10mS_delay_x_m(1);
return 1;}



/***************************************************************************************************************************************************/
ISR(USART_RX_vect){
switch (op_code){
case 'p':
case 'P': upload_hex(); break;}}



/***************************************************************************************************************************************************/
