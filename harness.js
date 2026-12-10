const Application = require('./lib/application')
const { DispatcherShutdownMode } = require('./lib/enums')

// A test case closing its window must not take the app down with it, and WinUI
// shuts down once its last window has closed unless told to wait.
Application.current.dispatcherShutdownMode = DispatcherShutdownMode.OnExplicitShutdown
