package npu

import chisel3.stage.ChiselStage

object EmitVerilog extends App {
  (new ChiselStage).emitVerilog(
    new MacArrayTop(),
    Array("--target-dir", "generated")
  )
}
