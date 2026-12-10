const binding = require('../binding')
const events = require('./events')
const { box, unbox } = require('./inspectable')
const Control = require('./control')
const RoutedEventArgs = require('./routed-event-args')

module.exports = exports = class WinUIToggleSwitch extends Control {
  static _events = {
    ...Control._events,
    ...events.declare(binding.toggleSwitchListen, {
      toggled: RoutedEventArgs
    })
  }

  _init() {
    return binding.toggleSwitchInit()
  }

  get isOn() {
    return binding.toggleSwitchIsOn(this._tag)
  }

  set isOn(value) {
    binding.toggleSwitchIsOn(this._tag, value)
  }

  get onContent() {
    return unbox(binding.toggleSwitchOnContent(this._tag))
  }

  set onContent(value) {
    binding.toggleSwitchOnContent(this._tag, box(value, 'onContent'))
  }

  get offContent() {
    return unbox(binding.toggleSwitchOffContent(this._tag))
  }

  set offContent(value) {
    binding.toggleSwitchOffContent(this._tag, box(value, 'offContent'))
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIToggleSwitch }
    }
  }
}
