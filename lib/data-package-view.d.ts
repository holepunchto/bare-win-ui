import WinUIObject = require('./object')

/** Data read from the clipboard, as a `DataPackageView`. */
interface WinUIDataPackageView extends WinUIObject {
  /** `DataPackageOperation` values combined with `|`. */
  readonly requestedOperation: number

  /** Whether the data has the format `formatId`, such as `StandardDataFormats.text`. */
  contains(formatId: string): boolean

  getTextAsync(): Promise<string>
}

declare class WinUIDataPackageView {
  protected constructor()
}

export = WinUIDataPackageView
