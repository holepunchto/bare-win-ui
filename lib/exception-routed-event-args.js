const binding = require('../binding')
const WinUIRoutedEventArgs = require('./routed-event-args')

module.exports = exports = class WinUIExceptionRoutedEventArgs extends WinUIRoutedEventArgs {
  _init() {
    throw new TypeError('ExceptionRoutedEventArgs cannot be constructed')
  }

  get errorMessage() {
    return binding.exceptionRoutedEventArgsErrorMessage(this._tag)
  }
}
