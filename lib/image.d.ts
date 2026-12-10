import { Wrapper } from 'bare-winrt-registry'
import WinUIExceptionRoutedEventArgs = require('./exception-routed-event-args')
import WinUIFrameworkElement = require('./framework-element')
import WinUIImageSource = require('./image-source')
import WinUIRoutedEventArgs = require('./routed-event-args')

/** An element that shows an image, as an `Image`. */
interface WinUIImage extends WinUIFrameworkElement<WinUIImage.Events> {
  /** What the image shows. Decoding happens later, and reports through the events. */
  get source(): WinUIImageSource | null
  set source(value: Wrapper | null)

  /** How the image is fitted to the element, as a `Stretch` value. */
  stretch: number
}

declare class WinUIImage {
  constructor()
}

declare namespace WinUIImage {
  export interface Events extends WinUIFrameworkElement.Events {
    imageOpened: [args: WinUIRoutedEventArgs]
    imageFailed: [args: WinUIExceptionRoutedEventArgs]
  }
}

export = WinUIImage
