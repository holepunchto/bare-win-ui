const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const Brush = require('./brush')
const DependencyObject = require('./dependency-object')
const FontFamily = require('./font-family')

module.exports = exports = class WinUITextElement extends DependencyObject {
  get fontSize() {
    return binding.textElementFontSize(this._tag)
  }

  set fontSize(value) {
    binding.textElementFontSize(this._tag, value)
  }

  get textDecorations() {
    return binding.textElementTextDecorations(this._tag)
  }

  set textDecorations(value) {
    binding.textElementTextDecorations(this._tag, value)
  }

  get characterSpacing() {
    return binding.textElementCharacterSpacing(this._tag)
  }

  set characterSpacing(value) {
    binding.textElementCharacterSpacing(this._tag, value)
  }

  get fontFamily() {
    return wrap(FontFamily, binding.textElementFontFamily(this._tag))
  }

  set fontFamily(value) {
    binding.textElementFontFamily(this._tag, adopt(value, 'fontFamily'))
  }

  get fontWeight() {
    return binding.textElementFontWeight(this._tag)
  }

  set fontWeight(value) {
    binding.textElementFontWeight(this._tag, value)
  }

  get fontStyle() {
    return binding.textElementFontStyle(this._tag)
  }

  set fontStyle(value) {
    binding.textElementFontStyle(this._tag, value)
  }

  get foreground() {
    return wrap(Brush, binding.textElementForeground(this._tag))
  }

  set foreground(value) {
    binding.textElementForeground(this._tag, adopt(value, 'foreground'))
  }
}
