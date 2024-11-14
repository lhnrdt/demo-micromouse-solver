/**
 * file system.h
 *
 *
 */

#ifndef SYSTEM_H
#define SYSTEM_H

/* Oscillator defines */
#define PLL_FREQUENCY 20000000UL // Crystal frequency (currently supports 7.3728Mhz, 16MHz and 20MHz) [Hz]

/* Interrupt Priorities*/
#define TIMER1_PRIORITY 3       // Timer1 interrupt priority
#define TIMER2_PRIORITY 5       // Timer2 interrupt priority
#define TIMER3_PRIORITY 4       // Timer3 interrupt priority
#define TIMER_GLOBAL_PRIORITY 7 // Global time interrupt priority
#define QEI_PRIORITY 6          // QEI interrupt priority
#define UART1_RX_PRIORITY 5     // UART1 interrupt priority
#define UART1_TX_PRIORITY 5     // UART1 interrupt priority
#define DMA_ADC_PRIORITY 6      // DMA ADC interrupt priority
#define DMA_UART_PRIORITY 1     // DMA UART interrupt priority
#define SWITCH_PRIORITY 2       // Switch interrupt priority [Change notification]

/* Pulse width modulation defines */
#define PWM_FREQUENCY 25000 // PWM frequency in [Hz]

/* Quadrature encoder defines */
#define QEI_XMODE 4                  // [counts per pulse]
#define QEI_RPM_SMOOTHING_FACTOR 0.8 // Smoothing factor for the RPM calculation [0-1]
#define QEI_MAX_DELTA_T 1e6          // Max time between updates [us]

/* UART defines */
#define UART_RXBUFFER_SIZE 128             // Size of the UART1 receive buffer [bytes]
#define UART_SENSOR_STREAM_INTERVAL_MS 100 // Interval between sensor stream updates [ms]

/* Sensor Filtering */
#define SENSORS_FILTER_WINDOW_SIZE 5   // Window size for the moving average filter

/* Protocl defines */
#define PROTOCOL_HASH_TABLE_SIZE 64 // Max number of commands that can be registered to the protocol
#define PROTOCOL_MAX_ARGC 10        // Max number of arguments that can be passed to a command

/* Serialize Character defines */
#define UART_MAZE_PIN_CHAR 'o'
#define UART_MAZE_HWALL_CHARS "---"
#define UART_MAZE_VWALL_CHAR '|'
#define UART_MAZE_NO_HWALL_CHARS "   "
#define UART_MAZE_NO_VWALL_CHAR ' '


#endif /* SYSTEM_H */