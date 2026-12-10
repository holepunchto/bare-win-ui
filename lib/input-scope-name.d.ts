import WinUIDependencyObject = require('./dependency-object')

/** A kind of text in an input scope, as an `InputScopeName`. */
interface WinUIInputScopeName extends WinUIDependencyObject {
  /** An `InputScopeNameValue` value. */
  nameValue: number
}

declare class WinUIInputScopeName {
  constructor()
  constructor(nameValue: number)
}

export = WinUIInputScopeName
