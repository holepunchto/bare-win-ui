import { Wrapper } from 'bare-winrt-registry'
import { Matrix4x4, Vector2 } from './structs'
import WinUICompositionClip = require('./composition-clip')
import WinUICompositionObject = require('./composition-object')

/** Something the compositor draws, as a `Visual`. */
interface WinUIVisual extends WinUICompositionObject {
  size: Vector2

  get clip(): WinUICompositionClip | null
  set clip(value: Wrapper | null)

  transformMatrix: Matrix4x4
}

declare class WinUIVisual {
  protected constructor()
}

export = WinUIVisual
