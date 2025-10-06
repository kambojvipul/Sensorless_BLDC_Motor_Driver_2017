//OSCILLATOR
#define INT8MHz 0b01110000
#define OPTION_INIT 0b10001000                /// disable Pull ups of PORTA and PORTB

// PORTA (PORTA)
#define TRISA_INIT 0b00000011             //Input - RA0- , (RA1 - V_U)   // Output (RA2 - U_H), (RA4 - V_H), (RA5 - W_H)
#define PORTA_INIT 0b00000000

// PORTB (PORTB)
#define TRISB_INIT 0b00000000
#define PORTB_INIT 0b00000000

// PORTC (PORTC)
#define TRISC_INIT 0b00001011           //Input - (RC0- V_STAR), (RC1 - V_V), (RC3 - V_W) // Output (RC5/P1A- U_L), (RC4/P1B - V_H), (RC2/P1D - W_L)
#define PORTC_INIT 0b00000000

// A/D AND COMPARATOR
#define CM1CON0_INIT 0b10000000

#define ANSEL_INIT 0b10110011          // Analog - RA0, (RA1 - V_U), (RC0- V_STAR), (RC1 - V_V), (RC3 - V_W)
#define ANSELH_INIT 0b00000010

#define ADCON0_INIT 0b10000001          // Right justified, ADON set
#define ADCON1_INIT 0b01010000          // Clock/16 of analog conversion

// PWM
#define CCP1CON_INIT 0b00001100         // 1100 = PWM mode; P1A, P1C active-high; P1B, P1D active-high
#define T2CON_INIT 0b00000100         // TMR2ON Set
#define PR2_INIT 0x7F // 64æS PWM period //127 dec

// Maximum Commutation time for startup
#define COMM_TIME_MAX 0x400

const unsigned char cCM2CON0[8]={0x00,0x93,0x81,0x90,0x83,0x91,0x80,0x00};
// !V_W  V_V  !V_U  V_W  !V_V  V_U

const unsigned char cPORTA[8]={0x00,0x04,0x04,0x10,0x10,0x20,0x20,0x00};
// U_H  U_H  V_H  V_H  W_H  W_H
// the low-side PWM-signal can be switched to the different I/O's either using PSTRCON,

// or changing between single, full-bridge forward and full bridge reverse mode
const unsigned char cCCP1CON[8]={0x00,0xCC,0x4E,0x4E,0x0C,0x0C,0xCC,0x00};
// V_L  W_L  W_L  U_L  U_L  V_L

const unsigned char cPSTRCON[8]={0x00,0x02,0x08,0x08,0x01,0x01,0x02,0x00};
// V_L  W_L  W_L  U_L  U_L  V_L

const unsigned char cPORTC[8]={0x00,0x10,0x04,0x04,0x20,0x20,0x10,0x00};
// V_L  W_L  W_L  U_L  U_L  V_L

signed char comm_state;

unsigned int comm_time,comm_time_max,comm_timer;
signed int phase_delay_counter;
//unsigned int phase_delay;
signed int phase_delay_counter;
bit zc_detected, comm_dir;

void commutate(void);

void main()
{
  OSCCON=INT8MHz; // configure for maximum speed.
   // operates at 1/2 speed at 4MHZ
  OPTION_REG=OPTION_INIT;
  TRISA=TRISA_INIT; // PORTA used for Speed input
  PORTA=PORTA_INIT; // and high side commutation transistors
  
  TRISC=TRISC_INIT; // PORTC used for low side commutation
  PORTC=PORTC_INIT;

  CM2CON0=0x80; // initial compatator settings  C2ON Set comparartor started.
  
  ANSEL=ANSEL_INIT; // configure RA0 as analog input
  ANSELH=ANSELH_INIT; // configure PORTB analog inputs (off)
  
  ADCON1 = ADCON1_INIT; // Make ready the ADC
  ADCON0 = ADCON0_INIT; // point at AN0 (RA0), right justified, Clock / 16
  
  comm_time_max=COMM_TIME_MAX; // initialise maximum commutation time.
  
  PR2=PR2_INIT; // configure Timer 2
  T2CON= T2CON_INIT;

  //pwm_demand=100; // configure CCP module for PWM
  
  //CCP1CON=CCP1CON_INIT;                                                        // Turn Off PWM
  comm_state=1; // ready to start commutating at state
  zc_detected =0;
  comm_dir=0;
  comm_time=0;
  
  PIE1.TMR2IE=1; // activate the Timer 2 interrupts
  INTCON.PEIE=1;
  INTCON.GIE=1;

  while(1)
  {
  }
}  //end main


void interrupt()
{
 if(PIR1.TMR2IF)
 {
  PIR1.TMR2IF=0;
  //T2CON = 0x04;
  
  ++comm_time;
  
  if(CM2CON0.C2OUT)zc_detected=1;

  if (comm_time>comm_time_max) // if the comm_timer reaches the maximum,then we have taken too long and we must commutate anyway..
  commutate();
  else if(zc_detected)
  {
   if (!(phase_delay_counter--)) // count down the phase to commutation.
   commutate(); // commutate
  }

 }
} //END INTERRUPT

void commutate()
{
 //CCP1CON=cCCP1CON[comm_state]; // lookup the CCP1CON state       //turn off PWM
 PORTC=cPORTC[comm_state]; // lookup the PORTC state
 
 PORTA=cPORTA[comm_state]; // lookup the PORTA state
 
 CM2CON0=cCM2CON0[comm_state]; // lookup the CM2CON0 state
 
 phase_delay_counter = comm_time/4;

 zc_detected=0; // clear our state variables
 comm_time=0;
 
 if (comm_dir) // // use comm_dir to specify the direction
 {
  if (++comm_state>6)comm_state=1;
 }
 else
 {
  CM2CON0^=0x10; // invert the polarity of the comparator
  if (--comm_state==0) comm_state=6;
 }
} //End Commutate

