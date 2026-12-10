import WinUIRoutedEventArgs = require('./routed-event-args')

/** The args of an event that reports a failure, as `ExceptionRoutedEventArgs`. */
interface WinUIExceptionRoutedEventArgs extends WinUIRoutedEventArgs {
  readonly errorMessage: string
}

declare class WinUIExceptionRoutedEventArgs {
  protected constructor()
}

export = WinUIExceptionRoutedEventArgs
