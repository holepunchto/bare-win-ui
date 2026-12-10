import WinUIObject = require('./object')

/** The args of the `textChanging` event of a text box, as `TextBoxTextChangingEventArgs`. */
interface WinUITextBoxTextChangingEventArgs extends WinUIObject {
  /** Whether the text changed, and not only its formatting. */
  readonly isContentChanging: boolean
}

declare class WinUITextBoxTextChangingEventArgs {
  protected constructor()
}

export = WinUITextBoxTextChangingEventArgs
