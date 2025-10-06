#line 1 "C:/Users/Pabeen/Desktop/Sensorless BLDC/sensorless bldc.c"
#line 32 "C:/Users/Pabeen/Desktop/Sensorless BLDC/sensorless bldc.c"
const unsigned char cCM2CON0[8]={0x00,0x93,0x81,0x90,0x83,0x91,0x80,0x00};


const unsigned char cPORTA[8]={0x00,0x04,0x04,0x10,0x10,0x20,0x20,0x00};




const unsigned char cCCP1CON[8]={0x00,0xCC,0x4E,0x4E,0x0C,0x0C,0xCC,0x00};


const unsigned char cPSTRCON[8]={0x00,0x02,0x08,0x08,0x01,0x01,0x02,0x00};


signed char comm_state;

unsigned int comm_time,comm_time_max,comm_timer;
signed int phase_delay_counter;
unsigned int phase_delay;


void main()
{
 OSCCON= 0b01110000 ;

 OPTION_REG= 0b10001000 ;
 TRISA= 0b00000011 ;
 PORTA= 0b00000000 ;

 TRISC= 0b00001011 ;
 PORTC= 0b00000000 ;

 CM2CON0=0x80;

 ANSEL= 0b10110011 ;
 ANSELH= 0b00000010 ;

 ADCON1 =  0b01010000 ;
 ADCON0 =  0b10000001 ;

 comm_time_max= 0x400 ;

 PR2= 0x7F ;
 T2CON=  0b00000100 ;

 CCP1CON= 0b00001100 ;
 comm_state=1;

 T2CON.TMR2IE=1;
 PIR1.PEIE=1;
 INTCON.GIE=1;

}
