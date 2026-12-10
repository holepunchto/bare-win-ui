const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const UIElement = require('./ui-element')
const WinUIObject = require('./object')

module.exports = exports = class WinUIUIElementCollection extends WinUIObject {
  get size() {
    return binding.uiElementCollectionSize(this._tag)
  }

  getAt(index) {
    return wrap(UIElement, binding.uiElementCollectionGetAt(this._tag, index))
  }

  indexOf(value) {
    const index = binding.uiElementCollectionIndexOf(this._tag, adopt(value, 'value'))

    return index === null ? null : { index }
  }

  append(value) {
    binding.uiElementCollectionAppend(this._tag, adopt(value, 'value'))
    return this
  }

  insertAt(index, value) {
    binding.uiElementCollectionInsertAt(this._tag, index, adopt(value, 'value'))
    return this
  }

  removeAt(index) {
    binding.uiElementCollectionRemoveAt(this._tag, index)
    return this
  }

  clear() {
    binding.uiElementCollectionClear(this._tag)
    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIUIElementCollection },

      size: this.size
    }
  }
}
