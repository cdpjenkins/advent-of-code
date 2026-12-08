#include "hatari.hpp"

#include <mint/osbind.h>

// NatFeats calls are made by executing the special opcodes 0x7300 (NATFEAT_ID) and
// 0x7301 (NATFEAT_CALL), with C-style arguments on the stack and the result in d0.
// On anything other than an emulator with NatFeats enabled they are illegal
// instructions, so availability is first checked by temporarily hooking the
// illegal-instruction vector (which requires supervisor mode).
// Based on tests/natfeats/nf_asmg.s from the Hatari sources.

extern "C" {
long nf_id(const char* name);
long nf_call(long id, ...);
long nf_detect();
}

asm(R"(
        .text
        .even
        .globl  nf_id
nf_id:
        .dc.w   0x7300
        rts

        .globl  nf_call
nf_call:
        .dc.w   0x7301
        rts

        .globl  nf_detect
nf_detect:
        moveq   #0,%d0
        move.l  %sp,%a1
        move.l  0x10.w,%a0
        move.l  #1f,0x10.w
        pea     nf_version_name
        subq.l  #4,%sp
        .dc.w   0x7300
        tst.l   %d0
        beq.s   1f
        moveq   #1,%d0
1:
        move.l  %a1,%sp
        move.l  %a0,0x10.w
        rts

nf_version_name:
        .asciz  "NF_VERSION"
        .even
)");

bool hatari_natfeats_available() {
    static const bool available = Supexec(nf_detect) != 0;
    return available;
}

void hatari_exit(int status) {
    if (!hatari_natfeats_available()) return;
    if (const long id = nf_id("NF_EXIT")) {
        nf_call(id, static_cast<long>(status));
    }
}
