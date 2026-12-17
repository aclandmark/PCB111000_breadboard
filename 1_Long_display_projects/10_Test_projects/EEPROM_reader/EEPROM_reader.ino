

#include "Header_file.h"
#include "display_header.h"


int main (void)                             //Example_16
{setup_HW;

if (!(watch_dog_reset)){
String_to_PC_B("\r\nAK to check EEPROM settings");
waitforkeypress_B();}

String_to_PC_B("\r\nPRN_H\t\t\t");
Hex_and_Int_to_PC_B(16,(eeprom_read_byte((uint8_t*)0x3FC)));newline_B();

String_to_PC_B("PRN_L\t\t\t");
Hex_and_Int_to_PC_B(16,(eeprom_read_byte((uint8_t*)0x3FB)));newline_B();

String_to_PC_B("Reset monitor\t\t");
Hex_and_Int_to_PC_B(16,(eeprom_read_byte((uint8_t*)0x3FA)));newline_B();

String_to_PC_B("Signature byte 2\t");
Hex_and_Int_to_PC_B(16,(eeprom_read_byte((uint8_t*)0x3F9))); newline_B();
String_to_PC_B("Signature byte 3\t");
Hex_and_Int_to_PC_B(16,(eeprom_read_byte((uint8_t*)0x3F8)));newline_B();

String_to_PC_B("Fuse_Ex\t\t\t");
Hex_and_Int_to_PC_B(16,(eeprom_read_byte((uint8_t*)0x3F7)));newline_B();

String_to_PC_B("Fuse_H 3\t\t");
Hex_and_Int_to_PC_B(16,(eeprom_read_byte((uint8_t*)0x3F6)));newline_B();

String_to_PC_B("Fuse_L 3\t\t");
Hex_and_Int_to_PC_B(16,(eeprom_read_byte((uint8_t*)0x3F5)));newline_B();

String_to_PC_B("Lock\t\t\t");
Hex_and_Int_to_PC_B(16,(eeprom_read_byte((uint8_t*)0x3F4)));newline_B();

eeprom_write_byte((uint8_t*)0x3FA, 0xFF);

String_to_PC_B("Reset monitor\t\t");
Hex_and_Int_to_PC_B(16,(eeprom_read_byte((uint8_t*)0x3FA)));newline_B();

String_to_PC_B("\r\nAK to repeat");
waitforkeypress_B();
SW_reset;}
