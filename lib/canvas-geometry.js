const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const WinUIObject = require('./object')

module.exports = exports = class WinUICanvasGeometry extends WinUIObject {
  static createPath(pathBuilder) {
    return wrap(
      WinUICanvasGeometry,
      binding.canvasGeometryCreatePath(adopt(pathBuilder, 'pathBuilder'))
    )
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUICanvasGeometry }
    }
  }
}
