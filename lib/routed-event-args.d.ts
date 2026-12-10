import WinUIObject = require('./object')

/** The args of an event that is routed through the element tree, as `RoutedEventArgs`. */
interface WinUIRoutedEventArgs extends WinUIObject {
  /** The object the event was first raised on. */
  readonly originalSource: WinUIObject | null
}

declare class WinUIRoutedEventArgs {
  constructor()
}

export = WinUIRoutedEventArgs
