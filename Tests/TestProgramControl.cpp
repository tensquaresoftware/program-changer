#include "ProgramControl.h"

#include "ProgramNumber.h"

namespace
{
class FakeProgramControl : public ProgramControl
{
  public:
    int getCurrentProgramNumber() const override { return program_.get(); }

    void setCurrentProgramNumber(int programNumber) override { program_.set(programNumber); }

    void incrementProgram() override { program_.increment(); }

    void decrementProgram() override { program_.decrement(); }

  private:
    ProgramNumber program_;
};

bool testControlMovesIndex()
{
    FakeProgramControl control;
    control.setCurrentProgramNumber(ProgramNumber::kMin + 2);
    control.incrementProgram();
    control.decrementProgram();
    return control.getCurrentProgramNumber() == ProgramNumber::kMin + 2;
}
} // namespace

bool runProgramControlTests()
{
    return testControlMovesIndex();
}
