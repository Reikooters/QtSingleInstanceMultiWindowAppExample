# QtSingleInstanceMultiWindowAppExample

> This application was built for learning purposes with the help of `GPT-5.4 mini`.

A small Qt Widgets application that demonstrates a **single-instance desktop app** design.

The app works like this:

- the first launched process becomes the **primary instance**
- later launches detect that an instance is already running
- those later launches send a message to the primary instance
- the primary instance opens a new window
- the second process exits immediately

This is a useful pattern for apps such as:
- file search tools
- editors
- launchers
- media managers
- desktop apps with shared in-memory state

## Why this project exists

This project is a learning and starter base for a future application.

It demonstrates:

- Qt application startup
- Qt Widgets UI
- signal/slot connections
- local inter-process communication
- single-instance process handling
- safe window tracking with `QPointer`
- top-level window ownership patterns

## How it works

The app is split into three main parts:

### `main.cpp`
Creates the Qt application object, sets metadata, creates the controller, and starts the event loop.

### `AppController`
Coordinates the app:
- decides whether this process is primary
- opens windows
- responds to messages from other launches
- tracks open windows
- holds shared application state

### `SingleInstanceServer`
Handles the single-instance mechanism using Qt local sockets:
- tries to become the primary instance
- listens for commands from later launches
- sends commands to the primary instance when this process is not primary

### `MainWindow`
Builds the UI:
- labels
- buttons
- refresh behavior
- calls back into the controller for app-level actions

## Single-instance behavior

When the app starts:

1. `SingleInstanceServer` tries to listen on a local server name.
2. If it succeeds, this process is the primary instance.
3. If it fails, another instance is already running.
4. The second launch connects to the primary instance and sends a command like `OPEN_WINDOW`.
5. The primary instance receives the command and opens a new window.
6. The second launch exits.

This means the application can be started multiple times, but only one process owns the shared in-memory state.

## UI behavior

Each window in the primary process can:

- open another window
- increment the shared counter
- request that all windows refresh their displayed data

The demo counter is only a placeholder for future shared application state.

## Qt concepts used here

### `QObject`
Base class for Qt objects that participate in:
- signals and slots
- parent-child ownership
- event-driven behavior

### Signals and slots
Qt uses signals and slots to connect events to actions.

Examples in this project:
- button clicks trigger callbacks
- the local server emits signals when another process connects
- the controller reacts to those signals

### `QPointer`
Used to track open windows safely.

If a window is closed and deleted, a `QPointer` automatically becomes `nullptr`, which prevents dangling pointer bugs.

### `Qt::WA_DeleteOnClose`
This attribute makes a window delete itself when the user closes it.

That works well together with `QPointer`:
- the window is actually destroyed
- tracked pointers become null automatically
- the controller can clean up its list safely

## Why the app uses an `AppController`

The controller keeps the architecture clean:

- `main.cpp` stays small
- windows do not contain startup logic
- IPC code stays separate from UI code
- shared state has one clear home

This makes the code easier to grow into a larger application.

## Build requirements

- Qt 6
- CMake
- a C++26-capable compiler

The project is configured as a Qt Widgets application and links against:
- `Qt6::Widgets`
- `Qt6::Network`

## Running

Build the project normally through CMake/your IDE, then run the executable.

If the app is already running and you launch it again:
- the existing instance opens a new window
- the new process exits

## Notes for readers

This is intentionally a **simple demonstration**, but it is structured in a way that can scale into a production app:

- one process owns shared state
- windows are lightweight
- IPC is isolated
- UI is separate from application control

That structure is a good foundation for a real desktop app.