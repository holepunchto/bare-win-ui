import { Wrapper } from 'bare-winrt-registry'
import WinUIBrush = require('./brush')
import WinUIFontFamily = require('./font-family')
import WinUIFrameworkElement = require('./framework-element')
import WinUIInlineCollection = require('./inline-collection')

/** An element that shows text, as a `TextBlock`. */
interface WinUITextBlock extends WinUIFrameworkElement {
  text: string

  fontSize: number

  /** The height of each line. 0 means the height of the font. */
  lineHeight: number

  /** How the height of each line is found, as a `LineStackingStrategy` value. */
  lineStackingStrategy: number

  get fontFamily(): WinUIFontFamily | null
  set fontFamily(value: Wrapper | null)

  get foreground(): WinUIBrush | null
  set foreground(value: Wrapper | null)

  /** A `TextAlignment` value. */
  textAlignment: number

  /** The runs of styled text the block shows. */
  readonly inlines: WinUIInlineCollection | null

  /** A `TextWrapping` value. */
  textWrapping: number

  /** The most lines to show. 0 means no limit. */
  maxLines: number

  /** How text that does not fit is cut off, as a `TextTrimming` value. */
  textTrimming: number
}

declare class WinUITextBlock {
  constructor()
}

export = WinUITextBlock
