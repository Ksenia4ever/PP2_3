#pragma once

#include <chrono>
#include <format>
#include <iostream>
#include <string>
#include <syncstream>
#include <thread>

void F(char setLetter, int operationIndex)
{
    // Uncomment if you want to see big task emulation
    /*
    const auto startName = std::format("З набору {} розпочато дію {}.", setLetter, operationIndex);
    std::osyncstream(std::cout) << startName << std::endl;

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    */

    const auto endName = std::format("З набору {} виконано дію {}.", setLetter, operationIndex);
    std::osyncstream(std::cout) << endName << std::endl;;
}
