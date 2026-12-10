const binding = require('../binding')
const wrap = require('./wrap')
const WinUIObject = require('./object')

module.exports = exports = class WinUICanvasDevice extends WinUIObject {
  _init(...args) {
    return binding.canvasDeviceInit(...args.slice(0, 1))
  }

  static getSharedDevice() {
    return wrap(WinUICanvasDevice, binding.canvasDeviceGetSharedDevice())
  }
}
