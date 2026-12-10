const binding = require('../binding')
const Inline = require('./inline')

module.exports = exports = class WinUIRun extends Inline {
  _init() {
    return binding.runInit()
  }

  get text() {
    return binding.runText(this._tag)
  }

  set text(value) {
    binding.runText(this._tag, value)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIRun }
    }
  }
}
