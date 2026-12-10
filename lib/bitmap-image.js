const binding = require('../binding')
const events = require('./events')
const uri = require('./uri')
const BitmapSource = require('./bitmap-source')
const ExceptionRoutedEventArgs = require('./exception-routed-event-args')
const RoutedEventArgs = require('./routed-event-args')

module.exports = exports = class WinUIBitmapImage extends BitmapSource {
  static _events = {
    ...BitmapSource._events,
    ...events.declare(binding.bitmapImageListen, {
      imageOpened: RoutedEventArgs,
      imageFailed: ExceptionRoutedEventArgs
    })
  }

  _init(...args) {
    if (args.length === 0) return binding.bitmapImageInit()

    return binding.bitmapImageInit(uri.from(args[0], 'uriSource'))
  }

  get uriSource() {
    return uri.to(binding.bitmapImageUriSource(this._tag))
  }

  set uriSource(value) {
    binding.bitmapImageUriSource(this._tag, uri.from(value, 'uriSource'))
  }
}
