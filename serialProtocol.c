#include <xc.h>
#include "serialProtocol.h"
#include "serialComms.h"
#include "myPWM.h"
#include "LEDcontrol.h"
#include <stdio.h>

/**
 * 
 * This function processes a command received from the PC.
 * 
 * It currently supports the following commands:
 * 
 * <setDC1 %d> - sets the duty cycle of the PWM output on pin 2 to the value
 *              specified in the command. The value is given in percent.
 *             Example: <setDC1 50> sets the duty cycle to 50%.
 * 
 * <setLED4 %d> - sets the state of LED4 to the value specified in the command.
 *             Example: <setLED4 1> sets LED4 to OFF.
 * 
 * <setLED5 %d> - sets the state of LED5 to the value specified in the command.
 *            Example: <setLED5 0> sets LED5 to ON.
 * 
 * <setLED6 %d> - sets the state of LED6 to the value specified in the command.
 *           Example: <setLED6 1> sets LED6 to OFF.
 * 
 * <setLED7 %d> - sets the state of LED7 to the value specified in the command.
 *           Example: <setLED7 0> sets LED7 to ON.
 * 
 * 
 * @param command The command to process.
 * @return void
 */
void processCommand(char *command)
{

    int dc1;
    int ledValue;
    char message[20];

    if (sscanf(command, "<setDC1 %d>", &dc1) == 1)
    {
        if (dc1 > 100)
            putsUART1("DC1 too high\n");
        else if (dc1 < 0)
            putsUART1("DC1 too low\n");
        else
        {
            setDC1((float) dc1 / 100);
            // send the new value back to the PC
            sprintf(message, "DC1 set to %d\n", dc1);
            putsUART1(message);
        }
    }
    else if (sscanf(command, "<setLED4 %d>", &ledValue) == 1)
    {
        setLED4(ledValue);
        sprintf(message, "LED4 set to %d\n", ledValue);
        putsUART1(message);
    }
    else if (sscanf(command, "<setLED5 %d>", &ledValue) == 1)
    {
        setLED5(ledValue);
        sprintf(message, "LED5 set to %d\n", ledValue);
        putsUART1(message);
    }
    else if (sscanf(command, "<setLED6 %d>", &ledValue) == 1)
    {
        setLED6(ledValue);
        sprintf(message, "LED6 set to %d\n", ledValue);
        putsUART1(message);
    }
    else if (sscanf(command, "<setLED7 %d>", &ledValue) == 1)
    {
        setLED7(ledValue);
        sprintf(message, "LED7 set to %d\n", ledValue);
        putsUART1(message);
    }
    else
    {
        putsUART1("Unknown command\n");
    }
}
