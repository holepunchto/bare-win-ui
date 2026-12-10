const binding = require('../binding')
const { adopt } = require('./handle')
const WinUIObject = require('./object')

module.exports = exports = class WinUICompositionPath extends WinUIObject {
  _init(source) {
    return binding.compositionPathInit(adopt(source, 'source'))
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUICompositionPath }
    }
  }
}
