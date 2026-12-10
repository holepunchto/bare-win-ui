const binding = require('../binding')
const { adopt } = require('./handle')
const events = require('./events')
const wrap = require('./wrap')
const FrameworkElement = require('./framework-element')
const ExceptionRoutedEventArgs = require('./exception-routed-event-args')
const ImageSource = require('./image-source')
const RoutedEventArgs = require('./routed-event-args')

module.exports = exports = class WinUIImage extends FrameworkElement {
  static _events = {
    ...FrameworkElement._events,
    ...events.declare(binding.imageListen, {
      imageOpened: RoutedEventArgs,
      imageFailed: ExceptionRoutedEventArgs
    })
  }

  _init() {
    return binding.imageInit()
  }

  get source() {
    return wrap(ImageSource, binding.imageSource(this._tag))
  }

  set source(value) {
    binding.imageSource(this._tag, adopt(value, 'source'))
  }

  get stretch() {
    return binding.imageStretch(this._tag)
  }

  set stretch(value) {
    binding.imageStretch(this._tag, value)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIImage }
    }
  }
}
