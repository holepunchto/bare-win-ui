import { Wrapper } from 'bare-winrt-registry'
import { Color, Vector3 } from './structs'
import WinUICompositionBrush = require('./composition-brush')
import WinUICompositionShadow = require('./composition-shadow')

/** A drop shadow, as a `DropShadow`. */
interface WinUIDropShadow extends WinUICompositionShadow {
  color: Color

  offset: Vector3

  blurRadius: number

  /** How opaque the shadow is, from 0 to 1. */
  opacity: number

  /** A brush whose opaque parts decide the shape of the shadow, or `null`. */
  get mask(): WinUICompositionBrush | null
  set mask(value: Wrapper | null)
}

declare class WinUIDropShadow {
  protected constructor()
}

export = WinUIDropShadow
