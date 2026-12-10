import { Wrapper } from 'bare-winrt-registry'
import WinUIBrush = require('./brush')
import WinUIControl = require('./control')
import WinUIFrameworkElement = require('./framework-element')
import WinUIInputScope = require('./input-scope')
import WinUIRoutedEventArgs = require('./routed-event-args')
import WinUITextBoxTextChangingEventArgs = require('./text-box-text-changing-event-args')
import WinUITextChangedEventArgs = require('./text-changed-event-args')

/** A box for editing text, as a `TextBox`. */
interface WinUITextBox extends WinUIControl<WinUITextBox.Events> {
  text: string

  /** Text shown while the box is empty. */
  placeholderText: string

  /** The brush the placeholder is drawn with. */
  get placeholderForeground(): WinUIBrush | null
  set placeholderForeground(value: Wrapper | null)

  isReadOnly: boolean

  /** Whether the box takes several lines. */
  acceptsReturn: boolean

  isSpellCheckEnabled: boolean

  selectionStart: number

  selectionLength: number

  /** A `TextWrapping` value. */
  textWrapping: number

  /** What the touch keyboard offers. */
  get inputScope(): WinUIInputScope | null
  set inputScope(value: Wrapper | null)

  /** A `TextAlignment` value. */
  textAlignment: number
}

declare class WinUITextBox {
  constructor()
}

declare namespace WinUITextBox {
  export interface Events extends WinUIFrameworkElement.Events {
    /** The text is changing, before it is drawn. */
    textChanging: [args: WinUITextBoxTextChangingEventArgs]
    textChanged: [args: WinUITextChangedEventArgs]
    selectionChanged: [args: WinUIRoutedEventArgs]
  }
}

export = WinUITextBox
