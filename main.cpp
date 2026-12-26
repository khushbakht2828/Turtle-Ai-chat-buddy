#include "ChatWindow.h"
#include <cstdlib>
#include <ctime>

int main()
{
    srand(time(0));    // different random replies each run

    ChatWindow app;
    app.run();

    return 0;
}