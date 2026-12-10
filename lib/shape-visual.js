const binding = require('../binding')
const wrap = require('./wrap')
const CompositionShapeCollection = require('./composition-shape-collection')
const ContainerVisual = require('./container-visual')

module.exports = exports = class WinUIShapeVisual extends ContainerVisual {
  get shapes() {
    return wrap(CompositionShapeCollection, binding.shapeVisualShapes(this._tag))
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIShapeVisual }
    }
  }
}
