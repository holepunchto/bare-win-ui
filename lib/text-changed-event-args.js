const WinUIRoutedEventArgs = require('./routed-event-args')

module.exports = exports = class WinUITextChangedEventArgs extends WinUIRoutedEventArgs {
  _init() {
    throw new TypeError('TextChangedEventArgs cannot be constructed')
  }
}
