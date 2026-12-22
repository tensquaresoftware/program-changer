#include "ProgramChangeRequest.h"

namespace
{
bool testStartsIdle()
{
    ProgramChangeRequest request;
    return !request.isPending() && !request.consume();
}

bool testRequestThenConsume()
{
    ProgramChangeRequest request;
    request.request();
    const bool pending = request.isPending();
    const bool consumed = request.consume();
    return pending && consumed && !request.isPending() && !request.consume();
}

bool testClearDropsPending()
{
    ProgramChangeRequest request;
    request.request();
    request.clear();
    return !request.isPending() && !request.consume();
}
} // namespace

bool runProgramChangeRequestTests()
{
    return testStartsIdle() && testRequestThenConsume() && testClearDropsPending();
}
