#include <linux/kd.h> //KDSETLED
#include <stdio.h>    //for print and scan functions
#include <sys/ioctl.h>
#include <unistd.h> //sleep()

int userInput; // variable for number user inputs

int
main ()
{
    printf ("Enter a number between 0 and 7: ");
    scanf ("%d", &userInput); // set userInput to user inputted variable
    int smallNumber
        = userInput; // small number is for numbers below 3 to realign the bcd

    if (userInput <= 7)
        {
            // If above 7 error output

            // Next 2 if statements change BCD of 241 on the keyboard to 421
            if (smallNumber >= 4 && smallNumber < 6)
                {
                    // Using small number to see if value needs to be shifted
                    // down to fit BCD

                    userInput = userInput - 2;
                }
            if (smallNumber <= 3 && smallNumber > 1)
                {
                    // increase the input by 2 if it's 2 or 3 to display
                    // properly
                    userInput = userInput + 2;
                }

            int keybitson = userInput; // turn on the bits equal to user input
            int keybitsoff = 0x0;

            ioctl (1, KDSETLED, keybitson); // turn leds equal to user input on
            sleep (1);
            ioctl (1, KDSETLED, keybitsoff); // turn leds off
            return 0;
        }
    else
        {
            printf ("Invalid Input."); // Error output if entered number is
                                       // bigger than
                                       // 7
            printf (" ");
        }
}
