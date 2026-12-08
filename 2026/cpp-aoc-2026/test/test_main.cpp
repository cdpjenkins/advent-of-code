#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"

#ifdef __MINT__
#include "hatari.hpp"
#endif

int main(int argc, char** argv) {
    const int status = doctest::Context(argc, argv).run();
#ifdef __MINT__
    hatari_exit(status);
#endif
    return status;
}
