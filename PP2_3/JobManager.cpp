#include <thread>

#include "F.h"
#include "JobManager.h"

JobManager::JobManager()
    : latches
    {
        std::latch{7},      // A,
        std::latch{8},      // B,
        std::latch{8},      // C,
        std::latch{9},      // D,
        std::latch{8 + 6},  // EF,
        std::latch{5 + 4},  // GH,
    }
{
}

void JobManager::Run()
{
    std::cout << "Обчислення розпочато." << std::endl;

    auto threads = std::to_array(
    {
        std::thread([this]() { Thread1(); }),
        std::thread([this]() { Thread2(); }),
        std::thread([this]() { Thread3(); }),
        std::thread([this]() { Thread4(); }),
        std::thread([this]() { Thread5(); }),
        std::thread([this]() { Thread6(); }),
        std::thread([this]() { Thread7(); }),
    });

    for (auto& th : threads)
    {
        if (th.joinable())
        {
            th.join();
        }
    }

    std::cout << "Обчислення завершено" << std::endl;
}

void JobManager::CallF_Down(char setLetter, int operationIndex, Latch down)
{
    F(setLetter, operationIndex);

    latches[down].count_down();
}

void JobManager::Wait_CallF_Down(Latch wait, char setLetter, int operationIndex, Latch down)
{
    latches[wait].wait();

    CallF_Down(setLetter, operationIndex, down);
}

void JobManager::Wait_CallF(Latch wait, char setLetter, int operationIndex)
{
    latches[wait].wait();

    F(setLetter, operationIndex);
}

void JobManager::Thread1()
{
    CallF_Down('a', 1, Latch::A);
    Wait_CallF_Down(Latch::A, 'b', 1, Latch::B);
    Wait_CallF_Down(Latch::A, 'b', 8, Latch::B);
    Wait_CallF_Down(Latch::A, 'c', 7, Latch::C);
    Wait_CallF_Down(Latch::A, 'd', 6, Latch::D);
    Wait_CallF_Down(Latch::B, 'e', 4, Latch::EF);
    Wait_CallF_Down(Latch::C, 'f', 3, Latch::EF);
    Wait_CallF_Down(Latch::C, 'g', 4, Latch::GH);
    Wait_CallF(Latch::EF, 'i', 2);
    Wait_CallF(Latch::GH, 'j', 1);
    Wait_CallF(Latch::GH, 'j', 8);
}

void JobManager::Thread2()
{
    CallF_Down('a', 2, Latch::A);
    Wait_CallF_Down(Latch::A, 'b', 2, Latch::B);
    Wait_CallF_Down(Latch::A, 'c', 1, Latch::C);
    Wait_CallF_Down(Latch::A, 'c', 8, Latch::C);
    Wait_CallF_Down(Latch::A, 'd', 7, Latch::D);
    Wait_CallF_Down(Latch::B, 'e', 5, Latch::EF);
    Wait_CallF_Down(Latch::C, 'f', 4, Latch::EF);
    Wait_CallF_Down(Latch::C, 'g', 5, Latch::GH);
    Wait_CallF(Latch::EF, 'i', 3);
    Wait_CallF(Latch::GH, 'j', 2);
}

void JobManager::Thread3()
{
    CallF_Down('a', 3, Latch::A);
    Wait_CallF_Down(Latch::A, 'b', 3, Latch::B);
    Wait_CallF_Down(Latch::A, 'c', 2, Latch::C);
    Wait_CallF_Down(Latch::A, 'd', 1, Latch::D);
    Wait_CallF_Down(Latch::A, 'd', 8, Latch::D);
    Wait_CallF_Down(Latch::B, 'e', 6, Latch::EF);
    Wait_CallF_Down(Latch::C, 'f', 5, Latch::EF);
    Wait_CallF_Down(Latch::D, 'h', 1, Latch::GH);
    Wait_CallF(Latch::EF, 'i', 4);
    Wait_CallF(Latch::GH, 'j', 3);
}

void JobManager::Thread4()
{
    CallF_Down('a', 4, Latch::A);
    Wait_CallF_Down(Latch::A, 'b', 4, Latch::B);
    Wait_CallF_Down(Latch::A, 'c', 3, Latch::C);
    Wait_CallF_Down(Latch::A, 'd', 2, Latch::D);
    Wait_CallF_Down(Latch::A, 'd', 9, Latch::D);
    Wait_CallF_Down(Latch::B, 'e', 7, Latch::EF);
    Wait_CallF_Down(Latch::C, 'f', 6, Latch::EF);
    Wait_CallF_Down(Latch::D, 'h', 2, Latch::GH);
    Wait_CallF(Latch::EF, 'i', 5);
    Wait_CallF(Latch::GH, 'j', 4);
}

void JobManager::Thread5()
{
    CallF_Down('a', 5, Latch::A);
    Wait_CallF_Down(Latch::A, 'b', 5, Latch::B);
    Wait_CallF_Down(Latch::A, 'c', 4, Latch::C);
    Wait_CallF_Down(Latch::A, 'd', 3, Latch::D);
    Wait_CallF_Down(Latch::B, 'e', 1, Latch::EF);
    Wait_CallF_Down(Latch::B, 'e', 8, Latch::EF);
    Wait_CallF_Down(Latch::C, 'g', 1, Latch::GH);
    Wait_CallF_Down(Latch::D, 'h', 3, Latch::GH);
    Wait_CallF(Latch::EF, 'i', 6);
    Wait_CallF(Latch::GH, 'j', 5);
}

void JobManager::Thread6()
{
    CallF_Down('a', 6, Latch::A);
    Wait_CallF_Down(Latch::A, 'b', 6, Latch::B);
    Wait_CallF_Down(Latch::A, 'c', 5, Latch::C);
    Wait_CallF_Down(Latch::A, 'd', 4, Latch::D);
    Wait_CallF_Down(Latch::B, 'e', 2, Latch::EF);
    Wait_CallF_Down(Latch::C, 'f', 1, Latch::EF);
    Wait_CallF_Down(Latch::C, 'g', 2, Latch::GH);
    Wait_CallF_Down(Latch::D, 'h', 4, Latch::GH);
    Wait_CallF(Latch::EF, 'i', 7);
    Wait_CallF(Latch::GH, 'j', 6);
}

void JobManager::Thread7()
{
    CallF_Down('a', 7, Latch::A);
    Wait_CallF_Down(Latch::A, 'b', 7, Latch::B);
    Wait_CallF_Down(Latch::A, 'c', 6, Latch::C);
    Wait_CallF_Down(Latch::A, 'd', 5, Latch::D);
    Wait_CallF_Down(Latch::B, 'e', 3, Latch::EF);
    Wait_CallF_Down(Latch::C, 'f', 2, Latch::EF);
    Wait_CallF_Down(Latch::C, 'g', 3, Latch::GH);
    Wait_CallF(Latch::EF, 'i', 1);
    Wait_CallF(Latch::EF, 'i', 8);
    Wait_CallF(Latch::GH, 'j', 7);
}

