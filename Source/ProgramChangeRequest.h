#pragma once

class ProgramChangeRequest
{
  public:
    void request() noexcept { pending_ = true; }
    bool isPending() const noexcept { return pending_; }
    void clear() noexcept { pending_ = false; }

    bool consume() noexcept
    {
        const bool wasPending = pending_;
        pending_ = false;
        return wasPending;
    }

  private:
    bool pending_ = false;
};
