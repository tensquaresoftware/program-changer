#pragma once

class ProgramControl
{
  public:
    virtual ~ProgramControl() = default;

    virtual int getCurrentProgramNumber() const = 0;
    virtual void setCurrentProgramNumber(int programNumber) = 0;
    virtual void incrementProgram() = 0;
    virtual void decrementProgram() = 0;
};
