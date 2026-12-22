#pragma once

#include <string>
#include <vector>

struct MidiOutputPort
{
    std::string identifier;
    std::string name;
};

class MidiOutputControl
{
  public:
    virtual ~MidiOutputControl() = default;

    virtual std::vector<MidiOutputPort> getMidiOutputPorts() const = 0;
    virtual std::string getMidiOutputIdentifier() const = 0;
    virtual void setMidiOutputIdentifier(std::string identifier) = 0;
};
