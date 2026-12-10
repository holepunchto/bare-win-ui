const binding = require('../binding')
const { adopt } = require('./handle')
const Panel = require('./panel')

module.exports = exports = class WinUICanvas extends Panel {
  _init() {
    return binding.canvasInit()
  }

  static setZIndex(element, index) {
    binding.canvasSetZIndex(adopt(element, 'element'), index)
    return this
  }

  static getLeft(element) {
    return binding.canvasGetLeft(adopt(element, 'element'))
  }

  static setLeft(element, length) {
    binding.canvasSetLeft(adopt(element, 'element'), length)
    return this
  }

  static getTop(element) {
    return binding.canvasGetTop(adopt(element, 'element'))
  }

  static setTop(element, length) {
    binding.canvasSetTop(adopt(element, 'element'), length)
    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUICanvas }
    }
  }
}
