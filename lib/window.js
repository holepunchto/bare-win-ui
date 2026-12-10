const binding = require('../binding')
const { adopt } = require('./handle')
const events = require('./events')
const wrap = require('./wrap')
const UIElement = require('./ui-element')
const WinUIAppWindow = require('./app-window')
const WinUIObject = require('./object')
const WinUIWindowSizeChangedEventArgs = require('./window-size-changed-event-args')

module.exports = exports = class WinUIWindow extends WinUIObject {
  static _events = events.declare(binding.windowListen, {
    sizeChanged: WinUIWindowSizeChangedEventArgs
  })

  _init() {
    return binding.windowInit()
  }

  get title() {
    return binding.windowTitle(this._tag)
  }

  set title(value) {
    binding.windowTitle(this._tag, value)
  }

  get content() {
    return wrap(UIElement, binding.windowContent(this._tag))
  }

  set content(value) {
    binding.windowContent(this._tag, adopt(value, 'content'))
  }

  get bounds() {
    return binding.windowBounds(this._tag)
  }

  get appWindow() {
    return wrap(WinUIAppWindow, binding.windowAppWindow(this._tag))
  }

  activate() {
    binding.windowActivate(this._tag)
    return this
  }

  close() {
    binding.windowClose(this._tag)
    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIWindow },

      title: this.title,
      bounds: this.bounds
    }
  }
}
