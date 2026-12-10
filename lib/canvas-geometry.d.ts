import { Wrapper } from 'bare-winrt-registry'
import WinUIObject = require('./object')

/** A Win2D geometry, as a `CanvasGeometry`. Wrap it in a `CompositionPath` to draw it. */
interface WinUICanvasGeometry extends WinUIObject {}

declare class WinUICanvasGeometry {
  protected constructor()

  /** The geometry of the path built by `pathBuilder`, a `CanvasPathBuilder`. */
  static createPath(pathBuilder: Wrapper): WinUICanvasGeometry | null
}

export = WinUICanvasGeometry
