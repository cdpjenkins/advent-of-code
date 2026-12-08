#pragma once

// Hatari emulator integration via the NatFeats interface.
// Only meaningful when running under Hatari with "--natfeats on" (off by default),
// so on real hardware or in normal interactive use these are all no-ops.

// True if NatFeats (and therefore Hatari's NF_EXIT) is available.
bool hatari_natfeats_available();

// If running under Hatari with NatFeats enabled, quit the emulator with the given
// exit code (which becomes Hatari's own exit code). Otherwise returns normally.
void hatari_exit(int status);
