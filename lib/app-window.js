const binding = require('../binding')
const events = require('./events')
const WinUIObject = require('./object')
const WinUIAppWindowClosingEventArgs = require('./app-window-closing-event-args')

module.exports = exports = class WinUIAppWindow extends WinUIObject {
  static _events = events.declare(binding.appWindowListen, {
    closing: WinUIAppWindowClosingEventArgs,
    destroying: WinUIObject
  })

  get id() {
    return binding.appWindowId(this._tag)
  }

  get size() {
    return binding.appWindowSize(this._tag)
  }

  get clientSize() {
    return binding.appWindowClientSize(this._tag)
  }

  get position() {
    return binding.appWindowPosition(this._tag)
  }

  get isVisible() {
    return binding.appWindowIsVisible(this._tag)
  }

  show(...args) {
    binding.appWindowShow(this._tag, ...args.slice(0, 1))
    return this
  }

  hide() {
    binding.appWindowHide(this._tag)
    return this
  }

  resize(width, height) {
    binding.appWindowResize(this._tag, width, height)
    return this
  }

  resizeClient(width, height) {
    binding.appWindowResizeClient(this._tag, width, height)
    return this
  }
}
