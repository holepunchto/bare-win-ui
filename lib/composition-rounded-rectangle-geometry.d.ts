import { Vector2 } from './structs'
import WinUICompositionGeometry = require('./composition-geometry')

/** A rounded rectangle, as a `CompositionRoundedRectangleGeometry`. */
interface WinUICompositionRoundedRectangleGeometry extends WinUICompositionGeometry {
  size: Vector2

  cornerRadius: Vector2

  offset: Vector2
}

declare class WinUICompositionRoundedRectangleGeometry {
  protected constructor()
}

export = WinUICompositionRoundedRectangleGeometry
