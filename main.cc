#include <drogon/drogon.h>
int main() {
    // Enable verbose logging
    drogon::app().setLogLevel(trantor::Logger::kTrace);

    // Print all registered routes
    drogon::app().registerBeginningAdvice([]() {
        LOG_INFO << "=== Registered Routes ===";
        // Routes will be logged automatically with TRACE level
    });

    // Set HTTP listener address and port
    drogon::app().addListener("0.0.0.0", 5555);
    // Load config file
    drogon::app().loadConfigFile("../config.json");
    // drogon::app().loadConfigFile("../config.yaml");
    // Run HTTP framework,the method will block in the internal event loop
    drogon::app().run();
    return 0;
}
