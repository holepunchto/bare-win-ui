const binding = require('../binding')
const wrap = require('./wrap')
const WinUIInputCursor = require('./input-cursor')

module.exports = exports = class WinUIInputSystemCursor extends WinUIInputCursor {
  static create(shape) {
    return wrap(WinUIInputSystemCursor, binding.inputSystemCursorCreate(shape))
  }

  get cursorShape() {
    return binding.inputSystemCursorCursorShape(this._tag)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIInputSystemCursor }
    }
  }
}
