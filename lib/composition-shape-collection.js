const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const CompositionShape = require('./composition-shape')
const CompositionObject = require('./composition-object')

module.exports = exports = class WinUICompositionShapeCollection extends CompositionObject {
  get size() {
    return binding.compositionShapeCollectionSize(this._tag)
  }

  getAt(index) {
    return wrap(CompositionShape, binding.compositionShapeCollectionGetAt(this._tag, index))
  }

  indexOf(value) {
    const index = binding.compositionShapeCollectionIndexOf(this._tag, adopt(value, 'value'))

    return index === null ? null : { index }
  }

  append(value) {
    binding.compositionShapeCollectionAppend(this._tag, adopt(value, 'value'))
    return this
  }

  insertAt(index, value) {
    binding.compositionShapeCollectionInsertAt(this._tag, index, adopt(value, 'value'))
    return this
  }

  removeAt(index) {
    binding.compositionShapeCollectionRemoveAt(this._tag, index)
    return this
  }

  clear() {
    binding.compositionShapeCollectionClear(this._tag)
    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUICompositionShapeCollection },

      size: this.size
    }
  }
}
