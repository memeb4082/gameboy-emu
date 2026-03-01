#pragma once
#include "common.h"


class CPU {

  public:
    CPU();
    void step();
    u8 a, f, b, c, d, e, h, l;
    u16 pc, sp;
    u16 fetch_data;
    u16 mem_dest;
    u8 cur_opcode;
    bool halt;
    bool stepping;
  private:
    void fetch();
    void decode(u8 opcode);
    void execute();
};
