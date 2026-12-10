const binding = require('../binding')
const { box, unbox } = require('./inspectable')
const Control = require('./control')

module.exports = exports = class WinUIContentControl extends Control {
  _init() {
    return binding.contentControlInit()
  }

  get content() {
    return unbox(binding.contentControlContent(this._tag))
  }

  set content(value) {
    binding.contentControlContent(this._tag, box(value, 'content'))
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIContentControl }
    }
  }
}
