const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const CompositionGeometry = require('./composition-geometry')

module.exports = exports = class WinUICompositionPathGeometry extends CompositionGeometry {
  get path() {
    return wrap(require('./composition-path'), binding.compositionPathGeometryPath(this._tag))
  }

  set path(value) {
    binding.compositionPathGeometryPath(this._tag, adopt(value, 'path'))
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUICompositionPathGeometry }
    }
  }
}
