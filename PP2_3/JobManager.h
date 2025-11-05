#pragma once
#include <latch>
#include <array>

class JobManager
{
public:
    enum Latch
    {
        A,
        B,
        C,
        D,
        EF,
        GH,

        _Total,
    };
    using TLatches = std::array<std::latch, Latch::_Total>;

    JobManager();

    void Run();

private:

    void CallF_Down(char setLetter, int operationIndex, Latch down);
    void Wait_CallF_Down(Latch wait, char setLetter, int operationIndex, Latch down);
    void Wait_CallF(Latch wait, char setLetter, int operationIndex);

    void Thread1();
    void Thread2();
    void Thread3();
    void Thread4();
    void Thread5();
    void Thread6();
    void Thread7();

    TLatches latches;
};

