const binding = require('../binding')
const WinUIRoutedEventArgs = require('./routed-event-args')

module.exports = exports = class WinUIKeyRoutedEventArgs extends WinUIRoutedEventArgs {
  _init() {
    throw new TypeError('KeyRoutedEventArgs cannot be constructed')
  }

  get key() {
    return binding.keyRoutedEventArgsKey(this._tag)
  }

  get originalKey() {
    return binding.keyRoutedEventArgsOriginalKey(this._tag)
  }

  get handled() {
    return binding.keyRoutedEventArgsHandled(this._tag)
  }

  set handled(value) {
    binding.keyRoutedEventArgsHandled(this._tag, value)
  }
}
