const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const Visual = require('./visual')

module.exports = exports = class WinUIElementCompositionPreview {
  constructor() {
    throw new TypeError('ElementCompositionPreview cannot be constructed')
  }

  static getElementVisual(element) {
    return wrap(
      Visual,
      binding.elementCompositionPreviewGetElementVisual(adopt(element, 'element'))
    )
  }

  static getElementChildVisual(element) {
    return wrap(
      Visual,
      binding.elementCompositionPreviewGetElementChildVisual(adopt(element, 'element'))
    )
  }

  static setElementChildVisual(element, visual) {
    binding.elementCompositionPreviewSetElementChildVisual(
      adopt(element, 'element'),
      adopt(visual, 'visual')
    )
    return this
  }
}
