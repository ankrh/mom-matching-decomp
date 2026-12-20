/* FUN_07689: calls cleanup routines, switches to text mode, prints a message and exits.
 */
#include "MOM.H"
void far FUN_07552(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_07689(char * p1)
{
    FUN_24AEF();
    FUN_1839A();
    FUN_24B6C();
    FUN_0A92A();
    FUN_07985();
    FUN_07902();
    FUN_07908(p1);
}

void far FUN_076B5(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16);
}

void far FUN_076FA(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_07795(void)
{
    __emit__(PAD16, 0, 0, 0);
}

void far FUN_077AD(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_078A9(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

