const binding = require('../binding')
const wrap = require('./wrap')
const WinUIObject = require('./object')

module.exports = exports = class WinUIRoutedEventArgs extends WinUIObject {
  _init() {
    return binding.routedEventArgsInit()
  }

  get originalSource() {
    return wrap(WinUIObject, binding.routedEventArgsOriginalSource(this._tag))
  }
}
