import { Wrapper } from 'bare-winrt-registry'
import WinUICompositionGeometry = require('./composition-geometry')
import WinUICompositionPath = require('./composition-path')

/** A geometry made from a path, as a `CompositionPathGeometry`. */
interface WinUICompositionPathGeometry extends WinUICompositionGeometry {
  get path(): WinUICompositionPath | null
  set path(value: Wrapper | null)
}

declare class WinUICompositionPathGeometry {
  protected constructor()
}

export = WinUICompositionPathGeometry
