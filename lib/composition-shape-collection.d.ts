import { Wrapper } from 'bare-winrt-registry'
import WinUICompositionObject = require('./composition-object')
import WinUICompositionShape = require('./composition-shape')

/** The shapes of a shape visual, as a `CompositionShapeCollection`. */
interface WinUICompositionShapeCollection extends WinUICompositionObject {
  readonly size: number

  getAt(index: number): WinUICompositionShape | null

  indexOf(value: Wrapper): { index: number } | null

  append(value: Wrapper): this

  insertAt(index: number, value: Wrapper): this

  removeAt(index: number): this

  clear(): this
}

declare class WinUICompositionShapeCollection {
  protected constructor()
}

export = WinUICompositionShapeCollection
