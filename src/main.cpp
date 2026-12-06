#include "app/Application.hpp"
#include "core/Log.hpp"

#include <exception>

int main(int /*argc*/, char** /*argv*/) {
    try {
        iskra::Application app;
        app.Run();
    } catch (const std::exception& e) {
        // The single place where fatal errors are caught.
        // By this point the stack is unwound and Application has cleaned up after itself.
        iskra::log::Critical("Fatal error: {}", e.what());
        return 1;
    }
    return 0;
}