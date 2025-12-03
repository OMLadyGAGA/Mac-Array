package npu

import chisel3._
import chisel3.util._

/** One MAC processing element: acc_out = acc_in + a * b */
class MacPE(val dataWidth: Int) extends Module {
  val io = IO(new Bundle {
    val a       = Input(SInt(dataWidth.W))
    val b       = Input(SInt(dataWidth.W))
    val accIn   = Input(SInt((2 * dataWidth).W))
    val accOut  = Output(SInt((2 * dataWidth).W))
  })

  val prod = io.a * io.b
  val acc  = RegInit(0.S((2 * dataWidth).W))

  acc := io.accIn + prod
  io.accOut := acc
}

/**
  * Simple R x C MAC array.
  * For simplicity, we feed the same a_row[i] and b_col[j] to each PE in that row/column.
  */
class MacArray(val rows: Int, val cols: Int, val dataWidth: Int) extends Module {
  val io = IO(new Bundle {
    val aRow = Input(Vec(rows, SInt(dataWidth.W)))   // vector of inputs per row
    val bCol = Input(Vec(cols, SInt(dataWidth.W)))   // vector of inputs per column
    val clear = Input(Bool())                        // clear all accumulators
    val accOut = Output(Vec(rows, Vec(cols, SInt((2 * dataWidth).W))))
  })

  // Create a 2D grid of PEs
  val pes = Seq.fill(rows, cols)(Module(new MacPE(dataWidth)))

  // Wire them
  for (r <- 0 until rows) {
    for (c <- 0 until cols) {
      val pe = pes(r)(c)

      pe.io.a := io.aRow(r)
      pe.io.b := io.bCol(c)

      // For "NPU-like" feel, each PE has an accumulator;
      // here we just feed 0 on clear, otherwise reuse the previous accOut.
      val accReg = RegInit(0.S((2 * dataWidth).W))

      when(io.clear) {
        accReg := 0.S
      }.otherwise {
        // next acc = previous acc + a*b
        accReg := accReg + (io.aRow(r) * io.bCol(c))
      }

      pe.io.accIn := accReg
      accReg      := pe.io.accOut

      io.accOut(r)(c) := pe.io.accOut
    }
  }
}

/** Top module for Verilator: 2x2 MAC array with simpler IO. */
class MacArrayTop extends Module {
  val dataWidth = 8
  val rows = 2
  val cols = 2

  val io = IO(new Bundle {
    val clk   = Input(Clock())      // not strictly needed; Chisel uses implicit clock
    val rst   = Input(Bool())
    val clear = Input(Bool())
    val aRow  = Input(Vec(rows, SInt(dataWidth.W)))
    val bCol  = Input(Vec(cols, SInt(dataWidth.W)))
    val accOut = Output(Vec(rows, Vec(cols, SInt((2 * dataWidth).W))))
  })

  // Tie Chisel's implicit clock/reset to explicit IO
  withClockAndReset(io.clk, io.rst) {
    val macArray = Module(new MacArray(rows, cols, dataWidth))

    macArray.io.clear := io.clear
    macArray.io.aRow  := io.aRow
    macArray.io.bCol  := io.bCol

    io.accOut := macArray.io.accOut
  }
}
