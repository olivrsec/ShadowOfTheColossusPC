#pragma once
#include <atomic>

// Set by the window thread. The EE scheduler stops the guest's clock and the
// audio callback plays silence, so the game resumes where it stopped.
namespace host_pause
{
    inline std::atomic<bool> active{false};
}
