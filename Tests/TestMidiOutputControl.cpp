#include "MidiOutputControl.h"

namespace
{
class FakeMidiOutputControl : public MidiOutputControl
{
  public:
    std::vector<MidiOutputPort> getMidiOutputPorts() const override { return ports_; }

    std::string getMidiOutputIdentifier() const override { return identifier_; }

    void setMidiOutputIdentifier(std::string identifier) override
    {
        identifier_ = std::move(identifier);
    }

    void addPort(std::string identifier, std::string name)
    {
        ports_.push_back({std::move(identifier), std::move(name)});
    }

  private:
    std::vector<MidiOutputPort> ports_;
    std::string identifier_;
};

bool testControlStoresIdentifier()
{
    FakeMidiOutputControl control;
    control.addPort("port-a", "Port A");
    control.setMidiOutputIdentifier("port-a");
    return control.getMidiOutputIdentifier() == "port-a" &&
           control.getMidiOutputPorts().size() == 1;
}
} // namespace

bool runMidiOutputControlTests()
{
    return testControlStoresIdentifier();
}
