/* FUN_M4920F: repeats two timed updates, calling FUN_0F878 with 50 and 100.
   FUN_M49247: repeats ten timed updates, calling FUN_0F878 with values from 10 to 100.
   FUN_M4927F: repeats twenty timed updates, calling FUN_0F878 with values from 5 to 100.
 */
#include "MOM.H"
void far FUN_M48E70(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M4920F(void)
{
    int i;

    for (i = 50; i < 101; i += 50) {
        FUN_07246();
        FUN_0F3BB(0, 255);
        FUN_0F878(i);
        FUN_0726C(1);
    }
}

void far FUN_M49247(void)
{
    int i;

    for (i = 10; i < 101; i += 10) {
        FUN_07246();
        FUN_0F3BB(0, 255);
        FUN_0F878(i);
        FUN_0726C(1);
    }
}

void far FUN_M4927F(void)
{
    int i;

    for (i = 5; i < 101; i += 5) {
        FUN_07246();
        FUN_0F3BB(0, 255);
        FUN_0F878(i);
        FUN_0726C(1);
    }
}

void far FUN_M492B7(void)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_M492EE(void)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0);
}

