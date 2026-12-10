const binding = require('../binding')
const WinUIObject = require('./object')

module.exports = exports = class WinUIWindowSizeChangedEventArgs extends WinUIObject {
  get size() {
    return binding.windowSizeChangedEventArgsSize(this._tag)
  }

  get handled() {
    return binding.windowSizeChangedEventArgsHandled(this._tag)
  }

  set handled(value) {
    binding.windowSizeChangedEventArgsHandled(this._tag, value)
  }
}
