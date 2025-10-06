Sensorless BLDC Motor Control (PIC Microcontroller)
This project implements a sensorless trapezoidal control scheme for a Brushless DC (BLDC) motor using a Microchip PIC microcontroller. Rotor position is determined by measuring the Back-EMF (BEMF) using a Zero-Crossing Detection (ZCD) technique.

>Key Control Summary
Trapezoidal Commutation (6-Step): Controls the 3-phase H-bridge by sequentially switching the high-side (PORTA) and low-side (PWM) drivers based on commutation state lookup tables.

Zero-Crossing Detection (ZCD): An internal Comparator (CM2CON0) compares the floating phase voltage against the virtual neutral point (V 
STAR
​
 ) to trigger the timing sequence.

Speed and Timing: Timer 2 acts as the high-resolution time base. Once ZC is detected, the system calculates the required 30 
∘
  electrical delay (phase_delay_counter = comm_time/4) before executing the next commutation step.

Robustness: Includes Forced Commutation (COMM_TIME_MAX) for reliable motor startup and stall prevention, and supports dynamic motor direction control (comm_dir) by inverting the commutation sequence and comparator polarity.

>Hardware Configuration Highlights
The PIC microcontroller is configured to use its internal 8 MHz oscillator.

H-Bridge Interface:

High-Side Drivers: Controlled by PORTA (RA2, RA4, RA5).

Low-Side Drivers (PWM): Controlled by the CCP module, with outputs steered to phases U, V, or W via CCP1CON and PSTRCON.

BEMF Sensing: Uses analog pins (RA1, RC1, RC3) for BEMF input and RC0 for the Virtual Neutral reference (V 
STAR
​
 ).

PWM Configuration: Timer 2 is configured with PR2 = 0x7F to set the PWM switching frequency.

>Operational Flow (Timer 2 Interrupt)
The control loop is executed entirely within the Timer 2 Interrupt.

Time Measurement: The time since the last commutation (comm_time) is constantly incremented.

Zero-Crossing Check: If the CM2CON0.C2OUT flag is set, zc_detected is marked.

Commutation Trigger:

If comm_time exceeds COMM_TIME_MAX, a forced commutate() occurs.

If zc_detected is true, the system waits for phase_delay_counter to count down to zero, then calls commutate().

Commutation Action (commutate()):

All drive registers (PORTA, PORTC, CM2CON0, etc.) are updated instantly from the 6-step lookup tables.

A new 30 
∘
  delay is calculated based on the previous 60 
∘
  duration: phase_delay_counter = comm_time/4;.

The commutation state (comm_state) is updated for the selected direction.
