import WinUIRoutedEventArgs = require('./routed-event-args')

/** The args of the `textChanged` event of a text box, as `TextChangedEventArgs`. */
interface WinUITextChangedEventArgs extends WinUIRoutedEventArgs {}

declare class WinUITextChangedEventArgs {
  protected constructor()
}

export = WinUITextChangedEventArgs
