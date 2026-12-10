import { Wrapper } from 'bare-winrt-registry'
import WinUIDependencyObject = require('./dependency-object')
import WinUIObject = require('./object')

/** Options for moving the focus, as `FindNextElementOptions`. */
interface WinUIFindNextElementOptions extends WinUIObject {
  /** The element to search within, or `null` for the whole window. */
  get searchRoot(): WinUIDependencyObject | null
  set searchRoot(value: Wrapper | null)
}

declare class WinUIFindNextElementOptions {
  constructor()
}

export = WinUIFindNextElementOptions
