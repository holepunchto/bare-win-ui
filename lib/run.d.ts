import WinUIInline = require('./inline')

/** A run of styled text in a text block, as a `Run`. */
interface WinUIRun extends WinUIInline {
  text: string
}

declare class WinUIRun {
  constructor()
}

export = WinUIRun
