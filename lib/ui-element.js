const binding = require('../binding')
const { adopt } = require('./handle')
const events = require('./events')
const wrap = require('./wrap')
const DependencyObject = require('./dependency-object')
const WinUIInputCursor = require('./input-cursor')
const WinUIKeyRoutedEventArgs = require('./key-routed-event-args')
const WinUIPointerRoutedEventArgs = require('./pointer-routed-event-args')
const WinUIRoutedEventArgs = require('./routed-event-args')
const WinUIXamlRoot = require('./xaml-root')
const WinUIGeneralTransform = require('./general-transform')

module.exports = exports = class WinUIUIElement extends DependencyObject {
  static _events = events.declare(binding.uiElementListen, {
    pointerPressed: WinUIPointerRoutedEventArgs,
    pointerReleased: WinUIPointerRoutedEventArgs,
    pointerMoved: WinUIPointerRoutedEventArgs,
    pointerCanceled: WinUIPointerRoutedEventArgs,
    gotFocus: WinUIRoutedEventArgs,
    lostFocus: WinUIRoutedEventArgs,
    keyDown: WinUIKeyRoutedEventArgs
  })

  transformToVisual(visual) {
    return wrap(
      WinUIGeneralTransform,
      binding.uiElementTransformToVisual(this._tag, adopt(visual, 'visual'))
    )
  }

  get xamlRoot() {
    return wrap(WinUIXamlRoot, binding.uiElementXamlRoot(this._tag))
  }

  set xamlRoot(value) {
    binding.uiElementXamlRoot(this._tag, adopt(value, 'xamlRoot'))
  }

  get transformMatrix() {
    return binding.uiElementTransformMatrix(this._tag)
  }

  set transformMatrix(value) {
    binding.uiElementTransformMatrix(this._tag, value)
  }

  get isHitTestVisible() {
    return binding.uiElementIsHitTestVisible(this._tag)
  }

  set isHitTestVisible(value) {
    binding.uiElementIsHitTestVisible(this._tag, value)
  }

  get protectedCursor() {
    return wrap(WinUIInputCursor, binding.uiElementProtectedCursor(this._tag))
  }

  set protectedCursor(value) {
    binding.uiElementProtectedCursor(this._tag, adopt(value, 'protectedCursor'))
  }

  get opacity() {
    return binding.uiElementOpacity(this._tag)
  }

  set opacity(value) {
    binding.uiElementOpacity(this._tag, value)
  }

  get useSystemFocusVisuals() {
    return binding.uiElementUseSystemFocusVisuals(this._tag)
  }

  set useSystemFocusVisuals(value) {
    binding.uiElementUseSystemFocusVisuals(this._tag, value)
  }

  focus(value) {
    return binding.uiElementFocus(this._tag, value)
  }

  capturePointer(value) {
    return binding.uiElementCapturePointer(this._tag, adopt(value, 'value'))
  }

  releasePointerCaptures() {
    binding.uiElementReleasePointerCaptures(this._tag)

    return this
  }

  measure(width, height) {
    binding.uiElementMeasure(this._tag, width, height)

    return this
  }

  updateLayout() {
    binding.uiElementUpdateLayout(this._tag)

    return this
  }

  get desiredSize() {
    return binding.uiElementDesiredSize(this._tag)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIUIElement }
    }
  }
}
