#include "VMacArrayTop.h"
#include "verilated.h"
#include "verilated_vcd_c.h"
#include <cstdio>
#include <cstring>

static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }


void print_array(auto* top, int cycle) {
    printf("Cycle %2d: accOut = [ %6d %6d ; %6d %6d ]\n",
                   cycle,
                   (int)top->accOut_0_0,
                   (int)top->accOut_0_1,
                   (int)top->accOut_1_0,
                   (int)top->accOut_1_1);
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    bool enable_wave = false;

    // Parse runtime flags
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "+wave") == 0 || strcmp(argv[i], "--wave") == 0) {
            enable_wave = true;
        }
    }

    if (getenv("WAVE"))
        enable_wave = true;

    if (enable_wave)
        printf("[WAVE] Waveform dumping ENABLED.\n");
    else
        printf("[WAVE] Waveform dumping DISABLED.\n");

    
    auto* top = new VMacArrayTop;

    
    // Setup tracer if enabled
    VerilatedVcdC* tfp = nullptr;
    if (enable_wave) {
        Verilated::traceEverOn(true);
        tfp = new VerilatedVcdC;
        top->trace(tfp, 99);
        tfp->open("dump.vcd");
    }

    // Init
    top->clk    = 0;
    top->rst_n  = 0;
    top->clear  = 0;
    top->enable = 0;

    top->aRow_0 = 0;
    top->aRow_1 = 0;
    top->bCol_0 = 0;
    top->bCol_1 = 0;
    print_array(top, -3);
    // Reset
    for (int i = 0; i < 4; ++i) {
        main_time++;
        top->clk = !top->clk;
        top->eval();
        if (enable_wave) tfp->dump(main_time);
    }
    top->rst_n = 1;
    print_array(top, -2);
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
        if (enable_wave) tfp->dump(main_time);
    }
    top->clear  = 0;
    top->enable = 1;
    print_array(top, -1);

    // Run for some cycles and print accumulators
    for (int cycle = 0; cycle < 10; ++cycle) {
        main_time++;
        top->clk = !top->clk;
        top->eval();
        if (enable_wave) tfp->dump(main_time);

        if (top->clk) { // rising edge
            print_array(top, cycle);
        }
    }
    
    if (enable_wave) {
        tfp->close();
        delete tfp;
    }

    top->final();
    delete top;
    return 0;
}
