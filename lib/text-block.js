const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const Brush = require('./brush')
const FontFamily = require('./font-family')
const InlineCollection = require('./inline-collection')
const FrameworkElement = require('./framework-element')

module.exports = exports = class WinUITextBlock extends FrameworkElement {
  _init() {
    return binding.textBlockInit()
  }

  get text() {
    return binding.textBlockText(this._tag)
  }

  set text(value) {
    binding.textBlockText(this._tag, value)
  }

  get fontSize() {
    return binding.textBlockFontSize(this._tag)
  }

  set fontSize(value) {
    binding.textBlockFontSize(this._tag, value)
  }

  get lineHeight() {
    return binding.textBlockLineHeight(this._tag)
  }

  set lineHeight(value) {
    binding.textBlockLineHeight(this._tag, value)
  }

  get lineStackingStrategy() {
    return binding.textBlockLineStackingStrategy(this._tag)
  }

  set lineStackingStrategy(value) {
    binding.textBlockLineStackingStrategy(this._tag, value)
  }

  get fontFamily() {
    return wrap(FontFamily, binding.textBlockFontFamily(this._tag))
  }

  set fontFamily(value) {
    binding.textBlockFontFamily(this._tag, adopt(value, 'fontFamily'))
  }

  get foreground() {
    return wrap(Brush, binding.textBlockForeground(this._tag))
  }

  set foreground(value) {
    binding.textBlockForeground(this._tag, adopt(value, 'foreground'))
  }

  get textAlignment() {
    return binding.textBlockTextAlignment(this._tag)
  }

  set textAlignment(value) {
    binding.textBlockTextAlignment(this._tag, value)
  }

  get inlines() {
    return wrap(InlineCollection, binding.textBlockInlines(this._tag))
  }

  get textWrapping() {
    return binding.textBlockTextWrapping(this._tag)
  }

  set textWrapping(value) {
    binding.textBlockTextWrapping(this._tag, value)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUITextBlock }
    }
  }
  get maxLines() {
    return binding.textBlockMaxLines(this._tag)
  }

  set maxLines(value) {
    binding.textBlockMaxLines(this._tag, value)
  }

  get textTrimming() {
    return binding.textBlockTextTrimming(this._tag)
  }

  set textTrimming(value) {
    binding.textBlockTextTrimming(this._tag, value)
  }
}
