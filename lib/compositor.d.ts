import { Wrapper } from 'bare-winrt-registry'
import { Color } from './structs'
import WinUIObject = require('./object')
import WinUICompositionColorBrush = require('./composition-color-brush')
import WinUICompositionGeometricClip = require('./composition-geometric-clip')
import WinUICompositionPathGeometry = require('./composition-path-geometry')
import WinUICompositionRoundedRectangleGeometry = require('./composition-rounded-rectangle-geometry')
import WinUICompositionSpriteShape = require('./composition-sprite-shape')
import WinUICompositionSurfaceBrush = require('./composition-surface-brush')
import WinUICompositionVisualSurface = require('./composition-visual-surface')
import WinUIDropShadow = require('./drop-shadow')
import WinUIShapeVisual = require('./shape-visual')
import WinUISpriteVisual = require('./sprite-visual')

/** Makes composition objects, as a `Compositor`. Get one from the `compositor` of any composition object. */
interface WinUICompositor extends WinUIObject {
  createShapeVisual(): WinUIShapeVisual | null

  createSpriteShape(): WinUICompositionSpriteShape | null
  createSpriteShape(geometry: Wrapper | null): WinUICompositionSpriteShape | null

  createPathGeometry(): WinUICompositionPathGeometry | null
  createPathGeometry(path: Wrapper | null): WinUICompositionPathGeometry | null

  createRoundedRectangleGeometry(): WinUICompositionRoundedRectangleGeometry | null

  createColorBrush(): WinUICompositionColorBrush | null
  createColorBrush(color: Color): WinUICompositionColorBrush | null

  createSpriteVisual(): WinUISpriteVisual | null

  createDropShadow(): WinUIDropShadow | null

  createVisualSurface(): WinUICompositionVisualSurface | null

  createSurfaceBrush(): WinUICompositionSurfaceBrush | null
  createSurfaceBrush(surface: Wrapper | null): WinUICompositionSurfaceBrush | null

  createGeometricClip(): WinUICompositionGeometricClip | null
  createGeometricClip(geometry: Wrapper | null): WinUICompositionGeometricClip | null
}

declare class WinUICompositor {
  constructor()
}

export = WinUICompositor
