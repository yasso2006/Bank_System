#include <stdio.h>
#include "colours.h"

void blue(void)
{
    printf("\033[34m");
}
void green(void)
{
    printf("\033[32m");
}
void red(void)
{
    printf("\033[31m");
}
void purple(void)
{
    printf("\033[35m");
}
void yellow(void)
{
    printf("\033[38;5;220m");
}
void black(void)
{
    printf("\033[30m");
}
void orange(void)
{
    printf("\033[38;5;208m");
}
void original(void)
{
   printf("\033[0m");
}
void cyan(void)
{
    printf("\033[36m");
}
void pink(void)
{
    printf("\033[38;5;205m");
}
void pale_green()
{
    printf("\033[38;5;120m");
}
//BACKGROUND OF TEXT COLOURS
void cyan_bkgnd(void)
{
    printf("\033[46m");
}
void white_bkgnd(void)
{
    printf("\033[107m");
}

