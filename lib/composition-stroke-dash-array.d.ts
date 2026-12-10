import WinUICompositionObject = require('./composition-object')

/** The lengths of the dashes and gaps of a stroke, in multiples of its thickness, as a `CompositionStrokeDashArray`. */
interface WinUICompositionStrokeDashArray extends WinUICompositionObject {
  readonly size: number

  getAt(index: number): number

  indexOf(value: number): { index: number } | null

  setAt(index: number, value: number): this

  insertAt(index: number, value: number): this

  removeAt(index: number): this

  append(value: number): this

  removeAtEnd(): this

  clear(): this
}

declare class WinUICompositionStrokeDashArray {
  protected constructor()
}

export = WinUICompositionStrokeDashArray
