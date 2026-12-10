import { Wrapper } from 'bare-winrt-registry'
import { Vector2 } from './structs'
import WinUICompositionObject = require('./composition-object')
import WinUIVisual = require('./visual')

/** A surface that shows a visual, as a `CompositionVisualSurface`. */
interface WinUICompositionVisualSurface extends WinUICompositionObject {
  get sourceVisual(): WinUIVisual | null
  set sourceVisual(value: Wrapper | null)

  sourceSize: Vector2

  sourceOffset: Vector2
}

declare class WinUICompositionVisualSurface {
  protected constructor()
}

export = WinUICompositionVisualSurface
