#include <cstdlib>

bool runProgramNumberTests();
bool runProgramChangeRequestTests();
bool runHostProgramsTests();
bool runProgramControlTests();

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
    return EXIT_SUCCESS;
}
