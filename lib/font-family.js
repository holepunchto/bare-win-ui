const binding = require('../binding')
const WinUIObject = require('./object')

module.exports = exports = class WinUIFontFamily extends WinUIObject {
  _init(familyName) {
    return binding.fontFamilyInit(familyName)
  }

  get source() {
    return binding.fontFamilySource(this._tag)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIFontFamily }
    }
  }
}
