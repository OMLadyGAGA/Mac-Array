// Simple 2x2 NPU-like MAC array
// acc[r][c] += aRow[r] * bCol[c] on each clock when enable=1

module MacArrayTop (
    input  wire        clk,
    input  wire        rst_n,      // active-low reset
    input  wire        clear,      // sync clear accumulators
    input  wire        enable,     // accumulate when high

    input  wire signed [7:0] aRow_0,
    input  wire signed [7:0] aRow_1,
    input  wire signed [7:0] bCol_0,
    input  wire signed [7:0] bCol_1,

    output reg  signed [15:0] accOut_0_0,
    output reg  signed [15:0] accOut_0_1,
    output reg  signed [15:0] accOut_1_0,
    output reg  signed [15:0] accOut_1_1
);

  wire signed [15:0] prod_0_0 = aRow_0 * bCol_0;
  wire signed [15:0] prod_0_1 = aRow_0 * bCol_1;
  wire signed [15:0] prod_1_0 = aRow_1 * bCol_0;
  wire signed [15:0] prod_1_1 = aRow_1 * bCol_1;

  always @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      accOut_0_0 <= 16'sd0;
      accOut_0_1 <= 16'sd0;
      accOut_1_0 <= 16'sd0;
      accOut_1_1 <= 16'sd0;
    end else if (clear) begin
      accOut_0_0 <= 16'sd0;
      accOut_0_1 <= 16'sd0;
      accOut_1_0 <= 16'sd0;
      accOut_1_1 <= 16'sd0;
    end else if (enable) begin
      accOut_0_0 <= accOut_0_0 + prod_0_0;
      accOut_0_1 <= accOut_0_1 + prod_0_1;
      accOut_1_0 <= accOut_1_0 + prod_1_0;
      accOut_1_1 <= accOut_1_1 + prod_1_1;
    end
  end

endmodule
