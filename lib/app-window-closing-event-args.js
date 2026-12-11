const binding = require('../binding')
const WinUIObject = require('./object')

module.exports = exports = class WinUIAppWindowClosingEventArgs extends WinUIObject {
  get cancel() {
    return binding.appWindowClosingEventArgsCancel(this._tag)
  }

  set cancel(value) {
    binding.appWindowClosingEventArgsCancel(this._tag, value)
  }
}
