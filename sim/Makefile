VERILATOR = verilator
TOP      = MacArrayTop
VERILOG  = ../generated/$(TOP).v

CFLAGS   = -O3 -flto -std=c++17

all: sim_mac_array

sim_mac_array: $(VERILOG) tb_mac_array.cpp
	$(VERILATOR) --cc $(VERILOG) \
	  --exe tb_mac_array.cpp \
	  --trace --trace-structs \
	  -CFLAGS "$(CFLAGS)" \
	  -o sim_mac_array
	$(MAKE) -C obj_dir -f V$(TOP).mk

run: sim_mac_array
	./obj_dir/sim_mac_array

clean:
	rm -rf obj_dir sim_mac_array
