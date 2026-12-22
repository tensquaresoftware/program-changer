#pragma once

#include <atomic>

class ProgramChangeRequest
{
  public:
    void request() noexcept { pending_.store(true); }
    bool isPending() const noexcept { return pending_.load(); }
    void clear() noexcept { pending_.store(false); }

    bool consume() noexcept { return pending_.exchange(false); }

  private:
    std::atomic<bool> pending_{false};
};
