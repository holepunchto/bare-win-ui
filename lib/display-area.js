const binding = require('../binding')
const wrap = require('./wrap')
const WinUIObject = require('./object')

module.exports = exports = class WinUIDisplayArea extends WinUIObject {
  static get primary() {
    return wrap(WinUIDisplayArea, binding.displayAreaPrimary())
  }

  static getFromWindowId(windowId, displayAreaFallback) {
    return wrap(WinUIDisplayArea, binding.displayAreaGetFromWindowId(windowId, displayAreaFallback))
  }

  get outerBounds() {
    return binding.displayAreaOuterBounds(this._tag)
  }

  get workArea() {
    return binding.displayAreaWorkArea(this._tag)
  }

  get isPrimary() {
    return binding.displayAreaIsPrimary(this._tag)
  }
}
