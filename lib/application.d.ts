import WinUIObject = require('./object')

/** The app, as an `Application`. */
interface WinUIApplication extends WinUIObject {
  /**
   * A `DispatcherShutdownMode` value. By default the app shuts down once its last window has
   * closed.
   */
  dispatcherShutdownMode: number
}

declare class WinUIApplication {
  protected constructor()

  /** The app the runtime started. */
  static readonly current: WinUIApplication | null
}

export = WinUIApplication
