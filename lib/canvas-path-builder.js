const binding = require('../binding')
const { adopt } = require('./handle')
const WinUIObject = require('./object')

module.exports = exports = class WinUICanvasPathBuilder extends WinUIObject {
  _init(resourceCreator) {
    return binding.canvasPathBuilderInit(adopt(resourceCreator, 'resourceCreator'))
  }

  beginFigure(x, y) {
    binding.canvasPathBuilderBeginFigure(this._tag, x, y)
    return this
  }

  addLine(x, y) {
    binding.canvasPathBuilderAddLine(this._tag, x, y)
    return this
  }

  addCubicBezier(x1, y1, x2, y2, x, y) {
    binding.canvasPathBuilderAddCubicBezier(this._tag, x1, y1, x2, y2, x, y)
    return this
  }

  addArc(x, y, radiusX, radiusY, ...rest) {
    binding.canvasPathBuilderAddArc(
      this._tag,
      x,
      y,
      radiusX,
      radiusY,
      ...rest.slice(0, rest.length >= 3 ? 3 : 2)
    )
    return this
  }

  endFigure(figureLoop) {
    binding.canvasPathBuilderEndFigure(this._tag, figureLoop)
    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUICanvasPathBuilder }
    }
  }
}
