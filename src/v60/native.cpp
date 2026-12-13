#include "v60/native.h"

#include "v60/interp.h"

#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <set>

namespace v60n {

// Control reached an address with no recompiled code (a path no MAME run
// took, so not in the seeds). Instead of stopping the game, run that one
// instruction on the reference interpreter (MAME's own decoders and
// handlers, the same semantics the recompiled code has) and go back to
// recompiled code at the next one. Set AF_V60_LOG_MISSES=1 to list each such
// address once on stderr, to add them to the seeds.
void NativeEnv::miss(v60::Core &c) {
    if (std::getenv("AF_V60_LOG_MISSES")) {
        static std::mutex m;
        static std::set<uint32_t> seen;
        const uint32_t pc = c.m_reg[32] & 0xffffff;
        std::lock_guard<std::mutex> lock(m);
        if (seen.insert(pc).second) std::fprintf(stderr, "V60: interpreted %06x (no recompiled code)\n", pc);
    }
    v60::Interp::step(c);
    ++count;
}

} // namespace v60n
