#include "core/App.h"

int main()
{
    // Static because in the browser run() never returns and main's stack goes away
    static shark::App app;
    return app.run();
}
