
_main:

;sensorless bldc.c,53 :: 		void main()
;sensorless bldc.c,55 :: 		OSCCON=INT8MHz; // configure for maximum speed.
	MOVLW      112
	MOVWF      OSCCON+0
;sensorless bldc.c,57 :: 		OPTION_REG=OPTION_INIT;
	MOVLW      136
	MOVWF      OPTION_REG+0
;sensorless bldc.c,58 :: 		TRISA=TRISA_INIT; // PORTA used for Speed input
	MOVLW      3
	MOVWF      TRISA+0
;sensorless bldc.c,59 :: 		PORTA=PORTA_INIT; // and high side commutation transistors
	CLRF       PORTA+0
;sensorless bldc.c,61 :: 		TRISC=TRISC_INIT; // PORTC used for low side commutation
	MOVLW      11
	MOVWF      TRISC+0
;sensorless bldc.c,62 :: 		PORTC=PORTC_INIT;
	CLRF       PORTC+0
;sensorless bldc.c,64 :: 		CM2CON0=0x80; // initial compatator settings
	MOVLW      128
	MOVWF      CM2CON0+0
;sensorless bldc.c,66 :: 		ANSEL=ANSEL_INIT; // configure RA0 as analog input
	MOVLW      179
	MOVWF      ANSEL+0
;sensorless bldc.c,67 :: 		ANSELH=ANSELH_INIT; // configure PORTB analog inputs (off)
	MOVLW      2
	MOVWF      ANSELH+0
;sensorless bldc.c,69 :: 		ADCON1 = ADCON1_INIT; // Make ready the ADC
	MOVLW      80
	MOVWF      ADCON1+0
;sensorless bldc.c,70 :: 		ADCON0 = ADCON0_INIT; // point at AN0 (RA0), right justified, Clock / 16
	MOVLW      129
	MOVWF      ADCON0+0
;sensorless bldc.c,72 :: 		comm_time_max=COMM_TIME_MAX; // initialise maximum commutation time.
	MOVLW      0
	MOVWF      _comm_time_max+0
	MOVLW      4
	MOVWF      _comm_time_max+1
;sensorless bldc.c,74 :: 		PR2=PR2_INIT; // configure Timer 2
	MOVLW      127
	MOVWF      PR2+0
;sensorless bldc.c,75 :: 		T2CON= T2CON_INIT;
	MOVLW      4
	MOVWF      T2CON+0
;sensorless bldc.c,77 :: 		CCP1CON=CCP1CON_INIT;
	MOVLW      12
	MOVWF      CCP1CON+0
;sensorless bldc.c,78 :: 		comm_state=1; // ready to start commutating at state
	MOVLW      1
	MOVWF      _comm_state+0
;sensorless bldc.c,80 :: 		T2CON.TMR2IE=1; // activate the Timer 2 interrupts
	BSF        T2CON+0, 1
;sensorless bldc.c,81 :: 		PIR1.PEIE=1;
	BSF        PIR1+0, 6
;sensorless bldc.c,82 :: 		INTCON.GIE=1;
	BSF        INTCON+0, 7
;sensorless bldc.c,84 :: 		}
L_end_main:
	GOTO       $+0
; end of _main
