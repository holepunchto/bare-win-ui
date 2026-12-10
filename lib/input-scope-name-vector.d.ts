import { Wrapper } from 'bare-winrt-registry'
import WinUIObject = require('./object')
import WinUIInputScopeName = require('./input-scope-name')

/** The names of an input scope, as an `IVector<InputScopeName>`. */
interface WinUIInputScopeNameVector extends WinUIObject {
  readonly size: number

  getAt(index: number): WinUIInputScopeName | null

  indexOf(value: Wrapper): { index: number } | null

  append(value: Wrapper): this

  insertAt(index: number, value: Wrapper): this

  removeAt(index: number): this

  clear(): this
}

declare class WinUIInputScopeNameVector {
  protected constructor()
}

export = WinUIInputScopeNameVector
