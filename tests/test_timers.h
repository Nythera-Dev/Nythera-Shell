#pragma once

#include "core/timer_manager.h"
#include "test_check.h"

#include <chrono>
#include <thread>

namespace nythera::test {
  // For fixtures with only one-shot timers. A cancelled debounce needs no wait.
  inline void drainOneShotTimers() {
    using namespace std::chrono;
    auto& timers = TimerManager::instance();
    const auto deadline = steady_clock::now() + seconds(5);
    for (int delay = timers.pollTimeoutMs(); delay >= 0; delay = timers.pollTimeoutMs()) {
      TEST_CHECK(steady_clock::now() + milliseconds(delay) <= deadline);
      std::this_thread::sleep_for(milliseconds(delay));
      timers.tick();
    }
  }
} // namespace nythera::test
