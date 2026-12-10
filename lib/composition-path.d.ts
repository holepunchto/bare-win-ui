import { Wrapper } from 'bare-winrt-registry'
import WinUIObject = require('./object')

/** A path for a composition path geometry, as a `CompositionPath`. */
interface WinUICompositionPath extends WinUIObject {}

declare class WinUICompositionPath {
  /** A path that draws `source`, such as a `CanvasGeometry`. */
  constructor(source: Wrapper)
}

export = WinUICompositionPath
