import { Wrapper } from 'bare-winrt-registry'
import { FontWeight } from './structs'
import WinUIBrush = require('./brush')
import WinUIDependencyObject = require('./dependency-object')
import WinUIFontFamily = require('./font-family')

/** The base of styled text, as a `TextElement`. */
interface WinUITextElement extends WinUIDependencyObject {
  fontSize: number

  /** `TextDecorations` values combined with `|`. */
  textDecorations: number

  /** The space between characters, in thousandths of the font size. */
  characterSpacing: number

  get fontFamily(): WinUIFontFamily | null
  set fontFamily(value: Wrapper | null)

  fontWeight: FontWeight

  /** A `FontStyle` value. */
  fontStyle: number

  get foreground(): WinUIBrush | null
  set foreground(value: Wrapper | null)
}

declare class WinUITextElement {
  protected constructor()
}

export = WinUITextElement
