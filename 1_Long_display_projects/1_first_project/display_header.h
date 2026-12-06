

#define zero "abcdef"                   //chars a,b,c,d,e and f are stored in an array named "zero"
#define one "bc"                        //chars b and c are stored in an array named "one"
#define two "abdeg"                     //Note: the compiler terminates each string in zero
#define three "abcdg"
#define four "bcfg"
#define five "acdfg"
#define six "gcdef"
#define seven "bca"
#define eight "abcdefg"
#define nine "gabcf"


/********************************************************/


#define a_off   PORTC |= (1 << PC5);
#define a_on  PORTC &= (~(1 << PC5));

#define b_off   PORTC |= (1 << PC3);
#define b_on  PORTC &= (~(1 << PC3));

#define c_off   PORTD |= (1 << PD5);
#define c_on  PORTD &= (~(1 << PD5));

#define d_off   PORTD |= (1 << PD3);
#define d_on  PORTD &= (~(1 << PD3));

#define e_off   PORTD |= (1 << PD2);
#define e_on  PORTD &= (~(1 << PD2));

#define f_off   PORTC |= (1 << PC4);
#define f_on  PORTC &= (~(1 << PC4));

#define g_off   PORTD |= (1 << PD6);
#define g_on  PORTD &= (~(1 << PD6));

#define dp_off   PORTD |= (1 << PD4);
#define dp_on  PORTD &= (~(1 << PD4));

/********************************************************/

#define digit_4_RH_on  PORTB |= (1 << PB1);
#define digit_4_RH_off  PORTB &= (~(1 << PB1));

#define digit_3_RH_on  PORTC |= (1 << PC2);
#define digit_3_RH_off  PORTC &= (~(1 << PC2));

#define digit_2_RH_on  PORTC |= (1 << PC1);
#define digit_2_RH_off  PORTC &= (~(1 << PC1));

#define digit_1_RH_on  PORTC |= (1 << PC0);
#define digit_1_RH_off  PORTC &= (~(1 << PC0)); 


#define digit_4_LH_on  PORTB |= (1 << PB2);
#define digit_4_LH_off  PORTB &= (~(1 << PB2));

#define digit_3_LH_on  PORTB |= (1 << PB5);
#define digit_3_LH_off  PORTB &= (~(1 << PB5));

#define digit_2_LH_on  PORTB |= (1 << PB0);
#define digit_2_LH_off  PORTB &= (~(1 << PB0));

#define digit_1_LH_on  PORTD |= (1 << PD7);
#define digit_1_LH_off  PORTD &= (~(1 << PD7));


/********************************************************/


#define Clear_segments    a_off;b_off;c_off;d_off;e_off;f_off;g_off;dp_off;

#define Clear_digits \
digit_1_RH_off;digit_2_RH_off;digit_3_RH_off;digit_4_RH_off;\
digit_1_LH_off;digit_2_LH_off;digit_3_LH_off;digit_4_LH_off;


/*********************************************************/
