#include "Vdecode_riscv.h"
#include <iostream>
#include <sys/time.h>

static inline double timestamp() {
  struct timeval t;
  gettimeofday(&t,nullptr);
  return t.tv_sec + 1e-6*t.tv_usec;
}


int main(int argc, char *argv[]) {

  const std::unique_ptr<VerilatedContext> contextp{new VerilatedContext};
  contextp->commandArgs(argc, argv);
  auto tb = new Vdecode_riscv;


  tb->mode64 = 1;
  tb->priv = 0;
  tb->page_fault = 0;
  tb->bad_page_permissions = 0;
  tb->irq = 0;
  tb->insn_pred = 0;
  tb->bpu_idx = 0;
  tb->insn_pred_target = 0xdeadbeefUL;
  tb->pc = 0x4;


  uint64_t illegal_insn = 0, valid_insn = 0;
  double now = timestamp();
  for(uint64_t op = 0; op <= (1UL<<32); op++) {
    tb->insn = op;
    tb->eval();
    if(tb->is_ii) {
      illegal_insn++;
    }
    else {
      valid_insn++;
    }
    //if((op & ((1UL<<26)-1)) == 0) {
    //std::cout << illegal_insn << "," << valid_insn << "\n";
    //}
  }
  now = timestamp()- now;
  std::cout << "took " << now << " seconds\n";
  std::cout << "found " << illegal_insn << " illegal insns\n";
  std::cout << "found " << valid_insn << " valid insns\n";
  std::cout << (static_cast<double>(valid_insn)/(valid_insn+illegal_insn)) << " fraction valid\n";
  
  delete tb;
  return 0;
}
