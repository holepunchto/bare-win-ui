import { Size } from './structs'
import WinUIObject = require('./object')

/** The args of the `sizeChanged` event of a window, as `WindowSizeChangedEventArgs`. */
interface WinUIWindowSizeChangedEventArgs extends WinUIObject {
  /** The new size of the window. */
  readonly size: Size

  handled: boolean
}

declare class WinUIWindowSizeChangedEventArgs {
  protected constructor()
}

export = WinUIWindowSizeChangedEventArgs
