#define _CRTDBG_MAP_ALLOC
#include "Menu.hpp"
#include <crtdbg.h>

// Initialize constant to avoid magic numbers and make the code more readable and maintainable
const int PROGRAM_EXIT_SUCCESS = 0;

int main() 
{
    //_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);  // Commented to prevent dumping fake memory leaks
    Menu& menuInstance = Menu::getInstance();
    return PROGRAM_EXIT_SUCCESS;
}
