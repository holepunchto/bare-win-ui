import { Inspectable, InspectableInput } from './structs'
import WinUIContentControl = require('./content-control')

/**
 * A dialog, as a `ContentDialog`. It will not open without a `xamlRoot`: use the `xamlRoot` of the
 * window content.
 */
interface WinUIContentDialog extends WinUIContentControl {
  get title(): Inspectable
  set title(value: InspectableInput)

  primaryButtonText: string

  secondaryButtonText: string

  closeButtonText: string

  /** The button pressed by Enter, as a `ContentDialogButton` value. */
  defaultButton: number

  /** Show the dialog. Resolves with a `ContentDialogResult` value when it closes. */
  showAsync(): Promise<number>

  /** Close the dialog, so that `showAsync()` resolves with `ContentDialogResult.None`. */
  hide(): this
}

declare class WinUIContentDialog {
  constructor()
}

export = WinUIContentDialog
