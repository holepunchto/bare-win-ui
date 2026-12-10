import { Wrapper } from 'bare-winrt-registry'
import WinUIDependencyObject = require('./dependency-object')
import WinUIObject = require('./object')
import WinUIResourceDictionary = require('./resource-dictionary')
import WinUIRoutedEventArgs = require('./routed-event-args')
import WinUIUIElement = require('./ui-element')

/** An element that takes part in layout, as a `FrameworkElement`. */
interface WinUIFrameworkElement<
  M extends Record<keyof M, unknown[]> = WinUIFrameworkElement.Events
> extends WinUIUIElement<M> {
  /** Force light or dark mode for the element, as an `ElementTheme` value. */
  requestedTheme: number

  /** Whether the element is drawn in light or dark mode, as an `ElementTheme` value. */
  readonly actualTheme: number

  /** The width the element asks for, or `NaN` to size it automatically. */
  width: number

  /** The height the element asks for, or `NaN` to size it automatically. */
  height: number

  /** The resources of the element, such as theme resources that override those of the template. */
  get resources(): WinUIResourceDictionary | null
  set resources(value: Wrapper | null)

  minWidth: number

  minHeight: number

  /** The width the element was given in the last layout. */
  readonly actualWidth: number

  /** The height the element was given in the last layout. */
  readonly actualHeight: number

  /** A `HorizontalAlignment` value. */
  horizontalAlignment: number

  /** A `VerticalAlignment` value. */
  verticalAlignment: number

  readonly parent: WinUIDependencyObject | null
}

declare class WinUIFrameworkElement<
  M extends Record<keyof M, unknown[]> = WinUIFrameworkElement.Events
> {
  protected constructor()
}

declare namespace WinUIFrameworkElement {
  export interface Events extends WinUIUIElement.Events {
    /** The element switched between light and dark mode. WinRT passes no args. */
    actualThemeChanged: [args: WinUIObject | null]
    loaded: [args: WinUIRoutedEventArgs]
  }
}

export = WinUIFrameworkElement
