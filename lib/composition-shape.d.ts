import { Vector2 } from './structs'
import WinUICompositionObject = require('./composition-object')

/** A shape in a shape visual, as a `CompositionShape`. */
interface WinUICompositionShape extends WinUICompositionObject {
  offset: Vector2
}

declare class WinUICompositionShape {
  protected constructor()
}

export = WinUICompositionShape
