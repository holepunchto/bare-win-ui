import { Wrapper } from 'bare-winrt-registry'
import WinUICompositionBrush = require('./composition-brush')
import WinUICompositionGeometry = require('./composition-geometry')
import WinUICompositionShape = require('./composition-shape')
import WinUICompositionStrokeDashArray = require('./composition-stroke-dash-array')

/** A shape drawn from a geometry, as a `CompositionSpriteShape`. */
interface WinUICompositionSpriteShape extends WinUICompositionShape {
  get geometry(): WinUICompositionGeometry | null
  set geometry(value: Wrapper | null)

  get fillBrush(): WinUICompositionBrush | null
  set fillBrush(value: Wrapper | null)

  get strokeBrush(): WinUICompositionBrush | null
  set strokeBrush(value: Wrapper | null)

  /** The lengths of the dashes and gaps. Change it to change the stroke. */
  readonly strokeDashArray: WinUICompositionStrokeDashArray | null

  strokeThickness: number
}

declare class WinUICompositionSpriteShape {
  protected constructor()
}

export = WinUICompositionSpriteShape
