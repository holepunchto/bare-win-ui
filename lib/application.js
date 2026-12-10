const binding = require('../binding')
const wrap = require('./wrap')
const WinUIObject = require('./object')

module.exports = exports = class WinUIApplication extends WinUIObject {
  static get current() {
    return wrap(WinUIApplication, binding.applicationCurrent())
  }

  get dispatcherShutdownMode() {
    return binding.applicationDispatcherShutdownMode(this._tag)
  }

  set dispatcherShutdownMode(value) {
    binding.applicationDispatcherShutdownMode(this._tag, value)
  }
}
