const binding = require('../binding')
const events = require('./events')
const Control = require('./control')
const RoutedEventArgs = require('./routed-event-args')

module.exports = exports = class WinUIPasswordBox extends Control {
  static _events = {
    ...Control._events,
    ...events.declare(binding.passwordBoxListen, {
      passwordChanged: RoutedEventArgs
    })
  }

  _init() {
    return binding.passwordBoxInit()
  }

  get passwordRevealMode() {
    return binding.passwordBoxPasswordRevealMode(this._tag)
  }

  set passwordRevealMode(value) {
    binding.passwordBoxPasswordRevealMode(this._tag, value)
  }

  get password() {
    return binding.passwordBoxPassword(this._tag)
  }

  set password(value) {
    binding.passwordBoxPassword(this._tag, value)
  }

  get placeholderText() {
    return binding.passwordBoxPlaceholderText(this._tag)
  }

  set placeholderText(value) {
    binding.passwordBoxPlaceholderText(this._tag, value)
  }
}
