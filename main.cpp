#include <locale>
#include "src/Agenda.h"

#ifdef _WIN32
#include <windows.h>
#endif


int main ()
{
    /************************************************************************************************************/

    #ifdef _WIN32                   /* O locale nao costuma funcionar na minha maquina. */
    SetConsoleOutputCP(CP_UTF8);    
    SetConsoleCP(CP_UTF8);
    #endif


    /* Caso seu sistema operacional seja linux, use: */

    // std::locale::global(std::locale(""));
    
    /************************************************************************************************************/

    /* Para compilar o programa digite no terminal:
    *
    * g++ main.cpp src/*.cpp -o ex.exe
    * ./ex
    */



    Agenda a;
    a.menu();
    return 0;
}