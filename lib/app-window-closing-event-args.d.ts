import WinUIObject = require('./object')

/** The args of the `closing` event of an app window, as `AppWindowClosingEventArgs`. */
interface WinUIAppWindowClosingEventArgs extends WinUIObject {
  /** Whether to keep the window open. */
  cancel: boolean
}

declare class WinUIAppWindowClosingEventArgs {
  protected constructor()
}

export = WinUIAppWindowClosingEventArgs
