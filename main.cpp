#include <QApplication>

#include "AppController.h"

int main(int argc, char* argv[]) {
    // Qt application object: required for widgets, event processing, and app-wide state.
    QApplication app(argc, argv);

    // Basic metadata used by Qt features such as settings and platform integration.
    QApplication::setApplicationName("QtSingleInstanceMultiWindowAppExample");
    QApplication::setOrganizationName("QtSingleInstanceMultiWindowAppExample");
    QApplication::setApplicationVersion("1.0");

    // Central coordinator for startup, windows, and single-instance handling.
    AppController controller(app);

    // If this process is not the primary instance and successfully notified the
    // already-running instance, it should exit immediately.
    if (!controller.start()) {
        return 0;
    }

    // Start Qt's event loop. This keeps the application alive until it quits.
    return app.exec();
}