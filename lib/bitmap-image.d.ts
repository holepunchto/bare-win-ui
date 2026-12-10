import WinUIBitmapSource = require('./bitmap-source')
import WinUIExceptionRoutedEventArgs = require('./exception-routed-event-args')
import WinUIRoutedEventArgs = require('./routed-event-args')

/**
 * A bitmap loaded from an address, as a `BitmapImage`. It reports its own decode, which an image
 * showing it does too, but an image keeps reporting for a bitmap it no longer shows.
 */
interface WinUIBitmapImage extends WinUIBitmapSource<WinUIBitmapImage.Events> {
  /** The address of the image, such as a file URI. */
  get uriSource(): URL | null
  set uriSource(value: URL | string | null)
}

declare class WinUIBitmapImage {
  constructor()
  constructor(uriSource: URL | string)
}

declare namespace WinUIBitmapImage {
  export interface Events {
    imageOpened: [args: WinUIRoutedEventArgs]
    imageFailed: [args: WinUIExceptionRoutedEventArgs]
  }
}

export = WinUIBitmapImage
