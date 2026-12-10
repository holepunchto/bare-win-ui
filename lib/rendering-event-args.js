const binding = require('../binding')
const WinUIObject = require('./object')

module.exports = exports = class WinUIRenderingEventArgs extends WinUIObject {
  get renderingTime() {
    return binding.renderingEventArgsRenderingTime(this._tag)
  }
}
