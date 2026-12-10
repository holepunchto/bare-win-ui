const binding = require('../binding')
const WinUIObject = require('./object')

module.exports = exports = class WinUIScrollViewerViewChangedEventArgs extends WinUIObject {
  _init() {
    return binding.scrollViewerViewChangedEventArgsInit()
  }

  get isIntermediate() {
    return binding.scrollViewerViewChangedEventArgsIsIntermediate(this._tag)
  }
}
