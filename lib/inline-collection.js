const binding = require('../binding')
const { adopt } = require('./handle')
const WinUIObject = require('./object')

module.exports = exports = class WinUIInlineCollection extends WinUIObject {
  get size() {
    return binding.inlineCollectionSize(this._tag)
  }

  append(value) {
    binding.inlineCollectionAppend(this._tag, adopt(value, 'value'))

    return this
  }

  clear() {
    binding.inlineCollectionClear(this._tag)

    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIInlineCollection }
    }
  }
}
