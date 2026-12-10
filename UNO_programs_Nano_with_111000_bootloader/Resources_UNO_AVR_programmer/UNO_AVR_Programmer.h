
void Prog_EEPROM(void);

void Program_Flash_Hex (void);
void Program_Flash_Text(void);
void Verify_Flash_Hex(void);
void Verify_Flash_Text(void);
void upload_hex(void);
void upload_text(void);

void set_up_target_parameters(void);



void Clock_period(void){for(int p = 0; p<= 3; p++){asm("nop");}}

#define PGClock_L 
#define PGClock_H Clock_period();

#define T0_delay_10ms 5,183
#define T0_delay_5ms 5,220
#define T0_delay_2ms 4,195
#define T0_delay_20ms 5,100
#define T0_delay_33ms 5,0
#define T1_delay_250mS 5,0xF85E
#define T1_delay_500mS 5,0xF0BD
#define T1_delay_1sec 5,0xE17B


char Suffix;													//Either P or space (i.e. 328P or 328 ).
signed int EE_top;												//Limits EEPROM space available for strings and data		

int text_start;												//First 5 addresses reserved to define string/data EEPROM partitions		

unsigned int  cmd_counter;											//Counts commands as they are downloaded from the PC
unsigned int prog_counter;											//Counts commands burned to flash
unsigned int  read_ops=0;										//Total number of commands read from flash
volatile int counter;										//Counts characters in a record as they are downloded from the PC
volatile int char_count;									//The number of askii character in a single record
volatile unsigned char Count_down;							//Counts commands as record is programmed
volatile int   tempInt1, tempInt2;							//Used to assemble commands and addresses as the are downloaded
int store[64];												//Used to store commands and address ready for the programmer
volatile unsigned char w_pointer,r_pointer;					//Read/write pointers to "store" to which hex file is saved
unsigned int Hex_cmd;										//Command read from flash during verification

unsigned char cmd_pin, resp_pin, clock_pin, reset_pin;		//Used to define the programming pins

unsigned int Hex_address;											//Address read from the hex file
unsigned int HW_address;												//Hard ware address (usually tracks Hex_address)
unsigned int page_address;									//Address of first location on a page of flash 
volatile unsigned int write_address;									//Address on page_buffer to which next command will be written

signed char short_record;									//Record  containing less that eight 16 bit commands
unsigned char page_offset;									//Address of first location on page buffer to be used
unsigned char space_on_page;									//Keeps a track of the space remaining on a page buffer
unsigned char Flash_flag;									//Indicates that the page buffer contains commands

signed char record_length;									//Num commands one one line of hex file (i.e. on one record)
signed char record_length_old;								//If record length changes, length of the previous one is important
signed char orphan;											//Indicates that the contents of a record span two flash pages
signed char section_break;									//Set to 1 if at least one page of flash memory will be unused.
signed char page_break;										//Page only partialy filled before programming next one starts
volatile signed char line_offset;							//LSB of address of first command in record (usually zero)
unsigned int prog_led_control;								//Used to control Leds as hex file is downloaded

unsigned char cal_factor=0; 								//Either default or user supplied

volatile char endoftext, text_started;
volatile char Rx_askii_char_old;                             //Required to check for a \r\n string
int address_in_flash;                                       //Address in flash at which text data is to be programmed
unsigned char  op_code;

char User_response;

unsigned int Last_Hex_Page;									//Last page used by hex (not used in this version)

unsigned char sig_byte_2, sig_byte_3;
signed int PageSZ;												//Size of a page of flash in 16 bit words
signed int PAmask;												//Used to obtain the flash page address from the hex address
unsigned int FlashSZ;											//Amount of flash memory in 16 bit words supplied on target device
int EE_size;													//EEPROM size
unsigned char Fuse_Ex, Fuse_H, Fuse_L, Lock;
int boot_address;
char Twd_EEPROM;


/************************************************************************************************************************************/
#define setup_328_HW \
CLKPR = (1 << CLKPCE);\
CLKPR = (1 << CLKPS0);\
setup_watchdog;\
ADMUX |= (1 << REFS0);\
initialise_IO;\
Set_LED_ports;\
LEDs_off;\
Timer_T0_sub(T0_delay_5ms);\
Define_programmining_pins;\
Reset_L;\
\
USART_init(0,25);

//Config_Xtal_port; and Xtal port

/************************************************************************************************************************************/
#define wdr()  __asm__ __volatile__("wdr")


#define setup_watchdog \
wdr();\
MCUSR &= ~(1<<WDRF);\
WDTCSR |= (1 <<WDCE) | (1<< WDE);\
WDTCSR = 0;


#define SW_reset {wdt_enable(WDTO_30MS);while(1);}



/************************************************************************************************************************************/
#define Initialise_variables_for_programming_flash \
prog_counter=0;  prog_led_control = 0; cmd_counter = 0; record_length_old=0;\
Flash_flag = 0;  HW_address = 0;  section_break = 0; orphan = 0;\
w_pointer = 0; r_pointer = 0; short_record=0;\
counter = 1;



/************************************************************************************************************************************/
#define Set_LED_ports 	DDRB = (1 << DDB0) | (1 << DDB1);
#define LEDs_on  PORTB |= (1 << PB0)|(1 << PB1);
#define LEDs_off  PORTB &= (~((1 << PB0)|(1 << PB1)));
#define toggle_LEDs PORTB ^= (1 << PB0)|(1 << PB1);



/*************************Atmega programming commands (see data sheet)******************************/
#define inc_w_pointer \
w_pointer++;\
w_pointer = w_pointer & 0x3F;


#define inc_r_pointer \
r_pointer++;\
r_pointer = r_pointer & 0b00111111;


#define Prog_enable 0xAC530000
#define Prog_enable_h 0xAC53

#define signature_bit_1 0x30000000
#define signature_bit_1_h 0x3000

#define signature_bit_2 0x30000100
#define signature_bit_2_h 0x3000
#define signature_bit_2_l 0x0100

#define signature_bit_3 0x30000200
#define signature_bit_3_h 0x3000
#define signature_bit_3_l 0x0200

#define read_fuse_bits 0x50000000
#define read_fuse_bits_h 0x5000

#define read_fuse_bits_H 0x58080000
#define read_fuse_bits_H_h 0x5808

#define read_lock_bits 0x58000000
#define read_lock_bits_h 0x5800

#define read_extended_fuse_bits 0x50080000
#define read_extended_fuse_bits_h 0x5008

#define write_lock_bits 0xACE00000
#define write_lock_bits_h 0xACE0

#define write_fuse_bits_H 0xACA80000
#define write_fuse_bits_H_h 0xACA8

#define write_fuse_bits 0xACA00000
#define write_fuse_bits_h 0xACA0

#define write_extended_fuse_bits 0xACA40000
#define write_extended_fuse_bits_h 0xACA4

#define Chip_erase 0xAC800000
#define Chip_erase_h 0xAC80



/************************************************************************************************************************************/
#define Define_programmining_pins  cmd_pin =  0x08; resp_pin = 0x10; clock_pin =  0x20; reset_pin = 0x08; DDRB |= 0x28; DDRC |= 0x08;
#define PGD_cmd_H PORTB |= cmd_pin
#define PGD_cmd_L PORTB &= ~(cmd_pin)
#define PGD_resp_H PINB & resp_pin
#define PGC_L PORTB &= ~(clock_pin)
#define PGC_H PORTB |= clock_pin
#define Reset_L PORTC &= ~(reset_pin)
#define Reset_H PORTC |= reset_pin



/************************************************************************************************************************************/
#define Atmel_powerup \
Timer_T0_sub(T0_delay_2ms);\
Reset_L;\
PGC_L;\
Timer_T0_sub(T0_delay_2ms);\
Reset_H;\
Timer_T0_sub(T0_delay_2ms);\
Reset_L;\
Timer_T0_sub(T0_delay_20ms);



/************************************************************************************************************************************/
#define Atmel_powerup_and_target_detect \
Atmel_powerup;\
while(1){if((Atmel_config(Prog_enable_h, 0)==0x53) && (Atmel_config(signature_bit_1_h, 0) == 0x1E))break;\
	else {sendString("Target_not_detected\r\n"); wdt_enable(WDTO_60MS);while(1);}}\
	\
	Twd_EEPROM = 5;\
\
sig_byte_2 = Atmel_config(signature_bit_2_h, signature_bit_2_l);\
sig_byte_3 = Atmel_config(signature_bit_3_h, signature_bit_3_l);\
\
if(sig_byte_2 == 0x95){\
\
	\
	switch (sig_byte_3)\
	{case 0x14: sendString("Atmega328");break;\
	case 0x0F: sendString("Atmega328P");break;\
	case 0x16: sendString("Atmega328PB");break;\
	default: sendString("Unrecognised_device");sendString("32KB");\
	newline();SW_reset;break;}\
	\
	PageSZ = 0x40;\
	PAmask = 0x3FC0;\
	FlashSZ = 0x4000;\
	EE_size = 0x400;\
	Fuse_Ex = 0xFD;\
	Fuse_H = 0xD0;\
	Fuse_L = 0xFF;\
	Lock = 0xEF;\
	boot_address = 0x3800;\
	\
	}\
	if(sig_byte_2 == 0x94){sendString("Atmega168/P");\
	PageSZ = 0x40;\
	PAmask = 0x1FC0;\
	FlashSZ = 0x2000;\
	EE_size = 0x200;\
	Fuse_Ex = 0xF8;\
	Fuse_H = 0xD5;\
	Fuse_L = 0xC2;\
	Lock = 0xEF;\
	boot_address = 0x1800;\
	}\
	EE_top = EE_size - 0x0D;


/************************************************************************************************************************************/
#define send_as_askii \
if((((Hex_cmd>>8)<0x20)||((Hex_cmd>>8)>0x7E))&&(((Hex_cmd & 0x00FF)<0x20)||((Hex_cmd & 0x00FF)>0x7E)))sendHex(16, Hex_cmd);\
else{if(((Hex_cmd>>8)>=0x20) && ((Hex_cmd>>8)<=0x7E) && ((Hex_cmd & 0x00FF)>=0x20) && ((Hex_cmd & 0x00FF)<=0x7E))\
{sendChar(Hex_cmd>>8); sendChar(Hex_cmd & 0x00FF);}\
else { if(((Hex_cmd>>8)>=0x20) && ((Hex_cmd>>8)<=0x7E)){sendChar(Hex_cmd>>8); sendCharasASKI(16, (Hex_cmd & 0x00FF));}\
if(((Hex_cmd & 0x00FF)>=0x20) && ((Hex_cmd & 0x00FF)<=0x7E)){sendCharasASKI(16, (Hex_cmd>>8)); sendChar(Hex_cmd & 0x00FF);}}}



/************************************************************************************************************************************/
#define initialise_IO \
MCUCR &= (~(1 << PUD));\
DDRB = 0;\
DDRC = 0;\
DDRD = 0;\
PORTB = 0x3F;\
PORTC = 0xFF;\
PORTD = 0xFF;\


#define Config_Xtal_port \
ASSR = (1 << AS2);	




/************************************************************************************************************************************/
#define User_prompt \
while(1){\
do{sendString("R?    ");}	 while((isCharavailable(250) == 0));\
User_response = receiveChar();\
if((User_response == 'R') || (User_response == 'r'))break;} sendString("\r\n");




/**************************************************************************************************************************************/
#define Prog_default_168_328_config_bytes \
\
Atmel_config(write_extended_fuse_bits_h, 0xFF );\
Atmel_config(write_fuse_bits_H_h, 0xD7 );\
Atmel_config(write_fuse_bits_h, 0xE2 );\
Atmel_config(write_lock_bits_h, 0xFF );

#define Prog_bootloader_config_bytes \
\
Atmel_config(write_extended_fuse_bits_h, Fuse_Ex);\
Atmel_config(write_fuse_bits_H_h, Fuse_H );\
Atmel_config(write_fuse_bits_h, Fuse_L );\
Atmel_config(write_lock_bits_h, Lock );

/*
Fuse_H		D0 gives boot loader section of 	2048 works starting at	0x3800  byte address 0x7000
			D2 									1024					0x3C00	
			D4									512						0x3E00
			D6									256						0x3F00
Prog_default_168_328_config_bytes assume use of the internal RC clock 
*|

/*************************************************************************************************************************************/
#define Verify_config_bytes \
sendString("Config bytes: Fuses extended, \
high, low and lock\t");\
\
sendString("\r\n");\
\
sendHex(16, Atmel_config(read_extended_fuse_bits_h, 0));\
sendHex(16, Atmel_config(read_fuse_bits_H_h,0));\
sendHex(16, Atmel_config(read_fuse_bits_h, 0));\
sendHex(16, Atmel_config(read_lock_bits_h, 0));\
sendChar('\t');\
if (op_code == 'P')sendString("For bootloader only");\
if (op_code == 'p')sendString("Set by user");


/**************************************************************************************************************************************/
#define Exit_programming_mode \
UCSR0B &= (~((1 << RXEN0) | (1<< TXEN0)));\
initialise_IO;\
Reset_H;\
while(1);


