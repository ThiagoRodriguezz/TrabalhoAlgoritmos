#include <locale>
#include "src/Agenda.h"
#include <windows.h>


int main ()
{

    /* Caso seu sistema operacional seja Windows use: */

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    /* Caso seu sistema operacional seja linux, use: */

    // std::locale::global(std::locale(""));

    Agenda a;
    a.menu();
    return 0;
}