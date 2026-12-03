
#include <avr/eeprom.h>
#include <util/delay.h>
#include <avr/io.h>
#include <avr/wdt.h>
#include <avr/interrupt.h>
#include <avr/eeprom.h>
#include <stdint.h>
#include <stdio.h>


char User_response;
char watch_dog_reset;

#define T0_delay_5ms 5,220
#define T0_delay_10ms 5,184
#define T1_delay_200ms 	3, 0x9E62

void Hex_verification (void);
void Verify_Flash (char);


/************************Main program subroutines*******************/
void text_programmer (void);
void hex_programmer(void);
void get_text(char);
void get_hex(char);




/************************SW_subroutines_V1*******************/
void new_record(void); 
void start_new_code_block(void);
void Program_record(void);
void copy_cmd_to_page_buffer(void);
void get_next_hex_cmd(void);
void write_page_SUB(int);
void erase_page_SUB(signed int);


/************************Basic_IO_and_timer_subroutines*******************/
void USART_init (unsigned char, unsigned char);
void sendString(char*);
char isCharavailable (int);
char receiveChar(void);
void sendChar(char);
char waitforkeypress(void);
void newline(void);
void Timer_T0_sub(char, unsigned char);
void Timer_T0_sub_with_interrupt(char, unsigned char);
void timer_T1_sub(char , unsigned int );

void Hex_to_PC(int);
void short_num_to_PC(char);



/************************Subroutines provided by .S file*******************/
extern void read_flash (void);
extern void clear_read_block(void);							//Required afer programming before flash can be read
extern void Page_erase (void);
extern void write_to_page_buffer(void);
extern void page_write(void);
extern void read_config_bytes(void);
extern void set_lock_byte (void);



int address_in_sram;										//addresses in SRAM at which text/hex data is stored
volatile char loc_in_mem_H, loc_in_mem_L;					//Used to pass addresses in SRAM to assembly routines

int address_in_flash;										//Address in flash at which text/hex data is to be programmed
volatile char Prog_mem_address_H, Prog_mem_address_L;		//Used to pass addresses in flash to the assembly subroutines
volatile char Flash_readout;								//Used by assembly routines to return data



/***************************Variales used to program hex file**************************************/

volatile int counter;										//Counts characters in a record as they are downloaded from the PC 
volatile int char_count;									//The number of askii character in a single record
volatile char Count_down;									//Counts commands as record is programmed
volatile int   tempInt1, tempInt2;							//Used to assemble commands and addresses as the are downloaded
int store[32];														//Used to store commands and address ready for the programmer 	(Also Used by text programmer)
volatile int w_pointer,r_pointer;							//Read/write pointers to "store" to which hex file is saved 	(Also Used by text programmer)
unsigned int Hex_cmd;										//command in array store copied here prior to being written to page buffer

int Hex_address;											//Address read from the hex file
int HW_address;												//Hard ware address (usually tracks Hex_address)
signed int page_address;									//Address of first location on a page of flash 
volatile int write_address;									//Address on page_buffer to which next command will be written
signed int PAmask;											//Used to obtain the flash page address from the hex address
signed int PageSZ;											//Size of a page of flash

signed char short_record;									//Record  containing less that eight 16 bit commands
signed char page_offset;									//Address of first location on page buffer to be used
signed char space_on_page;									//Keeps a track of the space remaining on a page buffer
char Flash_flag;											//Indicates that the page buffer contains commands

signed char record_length;									//Num commands on one line of hex file (i.e. on one record)
signed char record_length_old;								//If record length changes, length of the previous one is important
signed char orphan;
volatile signed char line_offset;							//LSB of address of first command in record (usually zero)
//unsigned int prog_led_control;								//Used to control Leds as hex file is downloaded

int  cmd_counter;											//Counts commands as they are downloaded from the PC
int prog_counter;											//Counts commands burned to flash
signed int  read_ops=0;										//Total number of commands read from flash

signed int FlashSZ = 0x1800;

/***************************Extra variables used to program text file**************************************/
volatile int txt_counter;									//Counts chars as they are downloaded from PC
volatile char endoftext, text_started;						//Use to control text file download 
volatile char Rx_askii_char_old;							//Required to check for a \r\n string



/**********************************************************************************/
#define delay_5ms 5,220
#define delay_20ms 5,100

#define five_msec_delay		Timer_T0_sub(delay_5ms);
#define twenty_msec_delay	Timer_T0_sub(delay_20ms);



/**********************************************************************************/


#define set_up_Nano328PB_HW \
CLKPR = (1 << CLKPCE);\
CLKPR = (1 << CLKPS0);\
	setup_watchdog;\
	ADMUX |= (1 << REFS0);\
	\
	Initialise_I_O;\
	USART_init(0,16);\
	for(char p = 0; p<= 100; p++){asm("nop");}


/**********************************************************************************/
#define setup_watchdog \
if (MCUSR & (1 << WDRF))watch_dog_reset = 1;\
wdr();\
MCUSR &= ~(1<<WDRF);\
WDTCSR |= (1 <<WDCE) | (1<< WDE);\
WDTCSR = 0;

#define wdr()  __asm__ __volatile__("wdr")

#define SW_reset {wdt_enable(WDTO_30MS);while(1);}






/**********************************************************************************/
#define  activity_leds \
DDRB |= (1 << DDB0) | (1 << DDB1);\
LED_1_off;\
LED_2_off;


/**********************************************************************************/
#define inc_r_pointer \
r_pointer++;\
r_pointer = r_pointer & 0x1F;


#define inc_w_pointer \
w_pointer++;\
w_pointer = w_pointer & 0x1F;


/**********************************************************************************/
#define LED_1_off	 PORTB &= (~(1 << PB1));
#define LED_1_on	 PORTB |= (1 << PB1);

#define LED_2_off	 PORTB &= (~(1 << PB0));
#define LED_2_on	 PORTB |= (1 << PB0);

#define LEDs_on	 PORTB |= (1 << PB1) | (1 << PB0);
#define LEDs_off	 PORTB &= (~((1 << PB1) | (1 << PB0)));


#define Initialise_I_O \
MCUCR &= (~(1 << PUD));\
DDRB = 0;\
DDRC = 0;\
DDRD = 0;\
PORTB = 0x3F;\
PORTC = 0xFF;\
PORTD = 0xFF;


/***********************Not Used***********************************************************/
#define cal_device \
eeprom_write_byte((uint8_t*)0x1FD, OSCCAL);\
if ((eeprom_read_byte((uint8_t*)0x1FE) > 0x0F)\
&&  (eeprom_read_byte((uint8_t*)0x1FE) < 0xF0) && (eeprom_read_byte((uint8_t*)0x1FE)\
== eeprom_read_byte((uint8_t*)0x1FF))) OSCCAL = eeprom_read_byte((uint8_t*)0x1FE);
