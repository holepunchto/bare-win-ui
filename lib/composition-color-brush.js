const binding = require('../binding')
const CompositionBrush = require('./composition-brush')

module.exports = exports = class WinUICompositionColorBrush extends CompositionBrush {
  get color() {
    return binding.compositionColorBrushColor(this._tag)
  }

  set color(value) {
    const { a, r, g, b } = value

    binding.compositionColorBrushColor(this._tag, a, r, g, b)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUICompositionColorBrush }
    }
  }
}
