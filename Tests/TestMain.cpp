#include <cstdlib>

bool runProgramNumberTests();
bool runProgramChangeRequestTests();
bool runHostProgramsTests();
bool runProgramControlTests();
bool runMidiChannelTests();
bool runMidiChannelControlTests();
bool runMidiOutputControlTests();

int main()
{
    if (!runProgramNumberTests())
        return EXIT_FAILURE;
    if (!runProgramChangeRequestTests())
        return EXIT_FAILURE;
    if (!runHostProgramsTests())
        return EXIT_FAILURE;
    if (!runProgramControlTests())
        return EXIT_FAILURE;
    if (!runMidiChannelTests())
        return EXIT_FAILURE;
    if (!runMidiChannelControlTests())
        return EXIT_FAILURE;
    if (!runMidiOutputControlTests())
        return EXIT_FAILURE;
    return EXIT_SUCCESS;
}
