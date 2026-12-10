const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const CompositionColorBrush = require('./composition-color-brush')
const CompositionGeometricClip = require('./composition-geometric-clip')
const CompositionPathGeometry = require('./composition-path-geometry')
const CompositionRoundedRectangleGeometry = require('./composition-rounded-rectangle-geometry')
const CompositionSpriteShape = require('./composition-sprite-shape')
const CompositionSurfaceBrush = require('./composition-surface-brush')
const CompositionVisualSurface = require('./composition-visual-surface')
const DropShadow = require('./drop-shadow')
const ShapeVisual = require('./shape-visual')
const SpriteVisual = require('./sprite-visual')
const WinUIObject = require('./object')

module.exports = exports = class WinUICompositor extends WinUIObject {
  _init() {
    return binding.compositorInit()
  }

  createShapeVisual() {
    return wrap(ShapeVisual, binding.compositorCreateShapeVisual(this._tag))
  }

  createSpriteShape(...args) {
    if (args.length === 0) {
      return wrap(CompositionSpriteShape, binding.compositorCreateSpriteShape(this._tag))
    }

    const [geometry] = args

    return wrap(
      CompositionSpriteShape,
      binding.compositorCreateSpriteShape(this._tag, adopt(geometry, 'geometry'))
    )
  }

  createPathGeometry(...args) {
    if (args.length === 0) {
      return wrap(CompositionPathGeometry, binding.compositorCreatePathGeometry(this._tag))
    }

    const [path] = args

    return wrap(
      CompositionPathGeometry,
      binding.compositorCreatePathGeometry(this._tag, adopt(path, 'path'))
    )
  }

  createRoundedRectangleGeometry() {
    return wrap(
      CompositionRoundedRectangleGeometry,
      binding.compositorCreateRoundedRectangleGeometry(this._tag)
    )
  }

  createColorBrush(...args) {
    if (args.length === 0) {
      return wrap(CompositionColorBrush, binding.compositorCreateColorBrush(this._tag))
    }

    const [{ a, r, g, b }] = args

    return wrap(CompositionColorBrush, binding.compositorCreateColorBrush(this._tag, a, r, g, b))
  }

  createSpriteVisual() {
    return wrap(SpriteVisual, binding.compositorCreateSpriteVisual(this._tag))
  }

  createDropShadow() {
    return wrap(DropShadow, binding.compositorCreateDropShadow(this._tag))
  }

  createVisualSurface() {
    return wrap(CompositionVisualSurface, binding.compositorCreateVisualSurface(this._tag))
  }

  createSurfaceBrush(...args) {
    if (args.length === 0) {
      return wrap(CompositionSurfaceBrush, binding.compositorCreateSurfaceBrush(this._tag))
    }

    const [surface] = args

    return wrap(
      CompositionSurfaceBrush,
      binding.compositorCreateSurfaceBrush(this._tag, adopt(surface, 'surface'))
    )
  }

  createGeometricClip(...args) {
    if (args.length === 0) {
      return wrap(CompositionGeometricClip, binding.compositorCreateGeometricClip(this._tag))
    }

    const [geometry] = args

    return wrap(
      CompositionGeometricClip,
      binding.compositorCreateGeometricClip(this._tag, adopt(geometry, 'geometry'))
    )
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUICompositor }
    }
  }
}
