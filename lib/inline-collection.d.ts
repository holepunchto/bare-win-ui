import { Wrapper } from 'bare-winrt-registry'
import WinUIObject = require('./object')

/** The inlines of a text block, as an `InlineCollection`. */
interface WinUIInlineCollection extends WinUIObject {
  readonly size: number

  /** Add an inline, such as a `Run`. */
  append(value: Wrapper): this

  clear(): this
}

declare class WinUIInlineCollection {
  protected constructor()
}

export = WinUIInlineCollection
