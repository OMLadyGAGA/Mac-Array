#include "VMacArrayTop.h"
#include "verilated.h"
#include <cstdio>

static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    auto* top = new VMacArrayTop;

    // Init
    top->clk    = 0;
    top->rst_n  = 0;
    top->clear  = 0;
    top->enable = 0;

    top->aRow_0 = 0;
    top->aRow_1 = 0;
    top->bCol_0 = 0;
    top->bCol_1 = 0;

    // Reset
    for (int i = 0; i < 4; ++i) {
        main_time++;
        top->clk = !top->clk;
        top->eval();
    }
    top->rst_n = 1;

    // Set inputs
    // aRow = [2, 3], bCol = [4, 5]
    top->aRow_0 = 2;
    top->aRow_1 = 3;
    top->bCol_0 = 4;
    top->bCol_1 = 5;

    top->clear  = 1;
    top->enable = 0;

    // One cycle of clear
    for (int i = 0; i < 2; ++i) {
        main_time++;
        top->clk = !top->clk;
        top->eval();
    }
    top->clear  = 0;
    top->enable = 1;

    // Run for some cycles and print accumulators
    for (int cycle = 0; cycle < 10; ++cycle) {
        main_time++;
        top->clk = !top->clk;
        top->eval();

        if (top->clk) { // rising edge
            printf("Cycle %2d: accOut = [ %6d %6d ; %6d %6d ]\n",
                   cycle,
                   (int)top->accOut_0_0,
                   (int)top->accOut_0_1,
                   (int)top->accOut_1_0,
                   (int)top->accOut_1_1);
        }
    }

    top->final();
    delete top;
    return 0;
}
