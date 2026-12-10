const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const Brush = require('./brush')
const DependencyObject = require('./dependency-object')
const FrameworkElement = require('./framework-element')

module.exports = exports = class WinUIControl extends FrameworkElement {
  get isEnabled() {
    return binding.controlIsEnabled(this._tag)
  }

  set isEnabled(value) {
    binding.controlIsEnabled(this._tag, value)
  }

  get background() {
    return wrap(Brush, binding.controlBackground(this._tag))
  }

  set background(value) {
    binding.controlBackground(this._tag, value === null ? null : adopt(value, 'background'))
  }

  get borderBrush() {
    return wrap(Brush, binding.controlBorderBrush(this._tag))
  }

  set borderBrush(value) {
    binding.controlBorderBrush(this._tag, value === null ? null : adopt(value, 'borderBrush'))
  }

  get foreground() {
    return wrap(Brush, binding.controlForeground(this._tag))
  }

  set foreground(value) {
    binding.controlForeground(this._tag, value === null ? null : adopt(value, 'foreground'))
  }

  get borderThickness() {
    return binding.controlBorderThickness(this._tag)
  }

  set borderThickness(value) {
    binding.controlBorderThickness(this._tag, value)
  }

  get padding() {
    return binding.controlPadding(this._tag)
  }

  set padding(value) {
    binding.controlPadding(this._tag, value)
  }

  get horizontalContentAlignment() {
    return binding.controlHorizontalContentAlignment(this._tag)
  }

  set horizontalContentAlignment(value) {
    binding.controlHorizontalContentAlignment(this._tag, value)
  }

  get verticalContentAlignment() {
    return binding.controlVerticalContentAlignment(this._tag)
  }

  set verticalContentAlignment(value) {
    binding.controlVerticalContentAlignment(this._tag, value)
  }

  get cornerRadius() {
    return binding.controlCornerRadius(this._tag)
  }

  set cornerRadius(value) {
    binding.controlCornerRadius(this._tag, value)
  }

  getTemplateChild(childName) {
    return wrap(DependencyObject, binding.controlGetTemplateChild(this._tag, childName))
  }
}
