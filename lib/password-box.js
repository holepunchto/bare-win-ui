const binding = require('../binding')
const { adopt } = require('./handle')
const retain = require('./retain')
const Brush = require('./brush')
const Control = require('./control')

module.exports = exports = class WinUIPasswordBox extends Control {
  static _events = {
    passwordChanged: binding.PASSWORD_BOX_EVENT_PASSWORD_CHANGED,
    gotFocus: binding.PASSWORD_BOX_EVENT_GOT_FOCUS,
    lostFocus: binding.PASSWORD_BOX_EVENT_LOST_FOCUS,
    loaded: binding.PASSWORD_BOX_EVENT_LOADED
  }

  _init() {
    return binding.passwordBoxInit()
  }

  _eventMask(mask) {
    if (this._subscription === undefined) this._subscription = binding.passwordBoxEvents(this)

    binding.passwordBoxEventMask(this._tag, this._subscription, mask)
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

  get placeholderForeground() {
    return retain(
      this,
      '_placeholderForeground',
      Brush,
      binding.passwordBoxPlaceholderForeground(this._tag)
    )
  }

  set placeholderForeground(value) {
    binding.passwordBoxPlaceholderForeground(this._tag, value === null ? null : adopt(value))

    this._placeholderForeground = value
  }

  _onpasswordchanged() {
    this.emit('passwordChanged')
  }

  _ongotfocus() {
    this.emit('gotFocus')
  }

  _onlostfocus() {
    this.emit('lostFocus')
  }

  _onloaded() {
    this.emit('loaded')
  }
}

exports.PASSWORD_REVEAL_MODE = {
  PEEK: binding.PASSWORD_REVEAL_MODE_PEEK,
  HIDDEN: binding.PASSWORD_REVEAL_MODE_HIDDEN,
  VISIBLE: binding.PASSWORD_REVEAL_MODE_VISIBLE
}
