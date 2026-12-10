const binding = require('../binding')
const { adopt } = require('./handle')
const events = require('./events')
const wrap = require('./wrap')
const DependencyObject = require('./dependency-object')
const ResourceDictionary = require('./resource-dictionary')
const RoutedEventArgs = require('./routed-event-args')
const UIElement = require('./ui-element')
const WinUIObject = require('./object')

module.exports = exports = class WinUIFrameworkElement extends UIElement {
  static _events = {
    ...UIElement._events,
    ...events.declare(binding.frameworkElementListen, {
      actualThemeChanged: WinUIObject,
      loaded: RoutedEventArgs
    })
  }

  get requestedTheme() {
    return binding.frameworkElementRequestedTheme(this._tag)
  }

  set requestedTheme(value) {
    binding.frameworkElementRequestedTheme(this._tag, value)
  }

  get actualTheme() {
    return binding.frameworkElementActualTheme(this._tag)
  }

  get width() {
    return binding.frameworkElementWidth(this._tag)
  }

  set width(value) {
    binding.frameworkElementWidth(this._tag, value)
  }

  get height() {
    return binding.frameworkElementHeight(this._tag)
  }

  set height(value) {
    binding.frameworkElementHeight(this._tag, value)
  }

  get resources() {
    return wrap(ResourceDictionary, binding.frameworkElementResources(this._tag))
  }

  set resources(value) {
    binding.frameworkElementResources(this._tag, adopt(value, 'resources'))
  }

  get minWidth() {
    return binding.frameworkElementMinWidth(this._tag)
  }

  set minWidth(value) {
    binding.frameworkElementMinWidth(this._tag, value)
  }

  get minHeight() {
    return binding.frameworkElementMinHeight(this._tag)
  }

  set minHeight(value) {
    binding.frameworkElementMinHeight(this._tag, value)
  }

  get actualWidth() {
    return binding.frameworkElementActualWidth(this._tag)
  }

  get actualHeight() {
    return binding.frameworkElementActualHeight(this._tag)
  }

  get horizontalAlignment() {
    return binding.frameworkElementHorizontalAlignment(this._tag)
  }

  set horizontalAlignment(value) {
    binding.frameworkElementHorizontalAlignment(this._tag, value)
  }

  get verticalAlignment() {
    return binding.frameworkElementVerticalAlignment(this._tag)
  }

  set verticalAlignment(value) {
    binding.frameworkElementVerticalAlignment(this._tag, value)
  }

  get parent() {
    return wrap(DependencyObject, binding.frameworkElementParent(this._tag))
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIFrameworkElement }
    }
  }
}
