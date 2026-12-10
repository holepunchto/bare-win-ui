import { Point, Rect } from './structs'
import WinUIDependencyObject = require('./dependency-object')

/** A transform between the coordinates of two elements, as a `GeneralTransform`. */
interface WinUIGeneralTransform extends WinUIDependencyObject {
  transformPoint(x: number, y: number): Point

  transformBounds(x: number, y: number, width: number, height: number): Rect

  readonly inverse: WinUIGeneralTransform | null
}

declare class WinUIGeneralTransform {
  protected constructor()
}

export = WinUIGeneralTransform
