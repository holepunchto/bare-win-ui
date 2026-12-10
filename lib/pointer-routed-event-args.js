const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const WinUIRoutedEventArgs = require('./routed-event-args')
const WinUIPointer = require('./pointer')
const WinUIPointerPoint = require('./pointer-point')

module.exports = exports = class WinUIPointerRoutedEventArgs extends WinUIRoutedEventArgs {
  _init() {
    throw new TypeError('PointerRoutedEventArgs cannot be constructed')
  }

  get pointer() {
    return wrap(WinUIPointer, binding.pointerRoutedEventArgsPointer(this._tag))
  }

  get handled() {
    return binding.pointerRoutedEventArgsHandled(this._tag)
  }

  set handled(value) {
    binding.pointerRoutedEventArgsHandled(this._tag, value)
  }

  getCurrentPoint(relativeTo) {
    return wrap(
      WinUIPointerPoint,
      binding.pointerRoutedEventArgsGetCurrentPoint(this._tag, adopt(relativeTo, 'relativeTo'))
    )
  }
}
