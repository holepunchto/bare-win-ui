import { Wrapper } from 'bare-winrt-registry'
import WinUIDataPackageView = require('./data-package-view')

/** The system clipboard, as `Clipboard`. Every member is static. */
declare class WinUIClipboard {
  protected constructor()

  /** What is on the clipboard. */
  static getContent(): WinUIDataPackageView | null

  /** Put a `DataPackage` on the clipboard. */
  static setContent(content: Wrapper | null): typeof WinUIClipboard

  static clear(): typeof WinUIClipboard

  /** Keep the data on the clipboard after the app exits. */
  static flush(): typeof WinUIClipboard
}

export = WinUIClipboard
