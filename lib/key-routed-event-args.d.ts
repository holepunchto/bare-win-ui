import WinUIRoutedEventArgs = require('./routed-event-args')

/** The args of a key event, as `KeyRoutedEventArgs`. */
interface WinUIKeyRoutedEventArgs extends WinUIRoutedEventArgs {
  /** A `VirtualKey` value. */
  readonly key: number

  /** The key before any input method changed it, as a `VirtualKey` value. */
  readonly originalKey: number

  /** Set to stop the event reaching the parent. */
  handled: boolean
}

declare class WinUIKeyRoutedEventArgs {
  protected constructor()
}

export = WinUIKeyRoutedEventArgs
