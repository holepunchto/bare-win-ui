const binding = require('../binding')
const { adopt } = require('./handle')
const events = require('./events')
const wrap = require('./wrap')
const Brush = require('./brush')
const Control = require('./control')
const InputScope = require('./input-scope')
const RoutedEventArgs = require('./routed-event-args')
const TextBoxTextChangingEventArgs = require('./text-box-text-changing-event-args')
const TextChangedEventArgs = require('./text-changed-event-args')

module.exports = exports = class WinUITextBox extends Control {
  static _events = {
    ...Control._events,
    ...events.declare(binding.textBoxListen, {
      textChanging: TextBoxTextChangingEventArgs,
      textChanged: TextChangedEventArgs,
      selectionChanged: RoutedEventArgs
    })
  }

  _init() {
    return binding.textBoxInit()
  }

  get text() {
    return binding.textBoxText(this._tag)
  }

  set text(value) {
    binding.textBoxText(this._tag, value)
  }

  get placeholderText() {
    return binding.textBoxPlaceholderText(this._tag)
  }

  set placeholderText(value) {
    binding.textBoxPlaceholderText(this._tag, value)
  }

  get placeholderForeground() {
    return wrap(Brush, binding.textBoxPlaceholderForeground(this._tag))
  }

  set placeholderForeground(value) {
    binding.textBoxPlaceholderForeground(
      this._tag,
      value === null ? null : adopt(value, 'placeholderForeground')
    )
  }

  get isReadOnly() {
    return binding.textBoxIsReadOnly(this._tag)
  }

  set isReadOnly(value) {
    binding.textBoxIsReadOnly(this._tag, value)
  }

  get acceptsReturn() {
    return binding.textBoxAcceptsReturn(this._tag)
  }

  set acceptsReturn(value) {
    binding.textBoxAcceptsReturn(this._tag, value)
  }

  get isSpellCheckEnabled() {
    return binding.textBoxIsSpellCheckEnabled(this._tag)
  }

  set isSpellCheckEnabled(value) {
    binding.textBoxIsSpellCheckEnabled(this._tag, value)
  }

  get selectionStart() {
    return binding.textBoxSelectionStart(this._tag)
  }

  set selectionStart(value) {
    binding.textBoxSelectionStart(this._tag, value)
  }

  get selectionLength() {
    return binding.textBoxSelectionLength(this._tag)
  }

  set selectionLength(value) {
    binding.textBoxSelectionLength(this._tag, value)
  }

  get textWrapping() {
    return binding.textBoxTextWrapping(this._tag)
  }

  set textWrapping(value) {
    binding.textBoxTextWrapping(this._tag, value)
  }

  get inputScope() {
    return wrap(InputScope, binding.textBoxInputScope(this._tag))
  }

  set inputScope(value) {
    binding.textBoxInputScope(this._tag, adopt(value, 'inputScope'))
  }

  get textAlignment() {
    return binding.textBoxTextAlignment(this._tag)
  }

  set textAlignment(value) {
    binding.textBoxTextAlignment(this._tag, value)
  }
}
