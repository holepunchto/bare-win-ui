import WinUIDependencyObject = require('./dependency-object')
import WinUIInputScopeNameVector = require('./input-scope-name-vector')

/** What kind of text an input takes, which decides what the touch keyboard offers, as an `InputScope`. */
interface WinUIInputScope extends WinUIDependencyObject {
  /** The kinds of text, of which the first is used. */
  readonly names: WinUIInputScopeNameVector | null
}

declare class WinUIInputScope {
  constructor()
}

export = WinUIInputScope
