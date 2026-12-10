const binding = require('../binding')
const Brush = require('./brush')

module.exports = exports = class WinUISolidColorBrush extends Brush {
  _init(...args) {
    if (args.length === 0) return binding.solidColorBrushInit()

    const [{ a, r, g, b }] = args

    return binding.solidColorBrushInit(a, r, g, b)
  }

  get color() {
    return binding.solidColorBrushColor(this._tag)
  }

  set color(value) {
    const { a, r, g, b } = value

    binding.solidColorBrushColor(this._tag, a, r, g, b)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUISolidColorBrush }
    }
  }
}
