#include <windows.h>
#include <iostream>

#include "JobManager.h"

void RunProgram()
{
    JobManager manager;
    manager.Run();
}

int main()
{
    try
    {
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);

        std::setlocale(LC_CTYPE, "uk_UA.UTF-8");

        RunProgram();
    }
    catch (std::exception ex)
    {
        std::cout << std::endl;
        std::cout << "Error:" << ex.what();
    }
}
