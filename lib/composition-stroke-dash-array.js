const binding = require('../binding')
const CompositionObject = require('./composition-object')

module.exports = exports = class WinUICompositionStrokeDashArray extends CompositionObject {
  get size() {
    return binding.compositionStrokeDashArraySize(this._tag)
  }

  getAt(index) {
    return binding.compositionStrokeDashArrayGetAt(this._tag, index)
  }

  indexOf(value) {
    const index = binding.compositionStrokeDashArrayIndexOf(this._tag, value)

    return index === null ? null : { index }
  }

  setAt(index, value) {
    binding.compositionStrokeDashArraySetAt(this._tag, index, value)
    return this
  }

  insertAt(index, value) {
    binding.compositionStrokeDashArrayInsertAt(this._tag, index, value)
    return this
  }

  removeAt(index) {
    binding.compositionStrokeDashArrayRemoveAt(this._tag, index)
    return this
  }

  append(value) {
    binding.compositionStrokeDashArrayAppend(this._tag, value)
    return this
  }

  removeAtEnd() {
    binding.compositionStrokeDashArrayRemoveAtEnd(this._tag)
    return this
  }

  clear() {
    binding.compositionStrokeDashArrayClear(this._tag)
    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUICompositionStrokeDashArray },

      size: this.size
    }
  }
}
