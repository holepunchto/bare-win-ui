import WinUITextElement = require('./text-element')

/** Text that flows with the text around it, as an `Inline`. */
interface WinUIInline extends WinUITextElement {}

declare class WinUIInline {
  protected constructor()
}

export = WinUIInline
