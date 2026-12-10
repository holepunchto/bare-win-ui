import WinUIObject = require('./object')
import WinUIDataPackageView = require('./data-package-view')

/** Data to put on the clipboard, as a `DataPackage`. */
interface WinUIDataPackage extends WinUIObject {
  setText(value: string): this

  /** `DataPackageOperation` values combined with `|`. */
  requestedOperation: number

  getView(): WinUIDataPackageView | null
}

declare class WinUIDataPackage {
  constructor()
}

export = WinUIDataPackage
