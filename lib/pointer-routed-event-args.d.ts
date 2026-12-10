import { Wrapper } from 'bare-winrt-registry'
import WinUIRoutedEventArgs = require('./routed-event-args')
import WinUIPointer = require('./pointer')
import WinUIPointerPoint = require('./pointer-point')

/** The args of a pointer event, as `PointerRoutedEventArgs`. */
interface WinUIPointerRoutedEventArgs extends WinUIRoutedEventArgs {
  readonly pointer: WinUIPointer | null

  /** Set to stop the event reaching the parent. */
  handled: boolean

  /** Where the pointer is, relative to `relativeTo`, or to the window if it is `null`. */
  getCurrentPoint(relativeTo: Wrapper | null): WinUIPointerPoint | null
}

declare class WinUIPointerRoutedEventArgs {
  protected constructor()
}

export = WinUIPointerRoutedEventArgs
