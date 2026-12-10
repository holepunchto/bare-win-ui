const binding = require('../binding')
const WinUIObject = require('./object')

module.exports = exports = class WinUITextBoxTextChangingEventArgs extends WinUIObject {
  get isContentChanging() {
    return binding.textBoxTextChangingEventArgsIsContentChanging(this._tag)
  }
}
