import { Wrapper } from 'bare-winrt-registry'
import { Matrix4x4, Size } from './structs'
import WinUIDependencyObject = require('./dependency-object')
import WinUIGeneralTransform = require('./general-transform')
import WinUIInputCursor = require('./input-cursor')
import WinUIKeyRoutedEventArgs = require('./key-routed-event-args')
import WinUIPointerRoutedEventArgs = require('./pointer-routed-event-args')
import WinUIRoutedEventArgs = require('./routed-event-args')
import WinUIXamlRoot = require('./xaml-root')

/** The base of everything drawn in XAML, as a `UIElement`. */
interface WinUIUIElement<
  M extends Record<keyof M, unknown[]> = WinUIUIElement.Events
> extends WinUIDependencyObject<M> {
  /** The transform from this element to the coordinates of `visual`, or of the window if it is `null`. */
  transformToVisual(visual: Wrapper | null): WinUIGeneralTransform | null

  /** What the element is drawn into, or `null` before it is loaded. */
  get xamlRoot(): WinUIXamlRoot | null
  set xamlRoot(value: Wrapper | null)

  transformMatrix: Matrix4x4

  /** Whether the element can be the target of pointer events. */
  isHitTestVisible: boolean

  /** The cursor shown over the element, or `null` for the default. */
  get protectedCursor(): WinUIInputCursor | null
  set protectedCursor(value: Wrapper | null)

  /** How opaque the element is, from 0 to 1. */
  opacity: number

  /** Whether WinUI draws its focus rectangle when the element has focus. */
  useSystemFocusVisuals: boolean

  /** Move the focus to the element, with `value` as a `FocusState` value. Returns whether it took it. */
  focus(value: number): boolean

  /** Keep sending the gesture of `value`, a `Pointer`, to this element. Returns whether it worked. */
  capturePointer(value: Wrapper): boolean

  /** Stop sending the rest of any gestures to this element. */
  releasePointerCaptures(): this

  /** Ask how big the element wants to be within `width` by `height`. Read the answer from `desiredSize`. */
  measure(width: number, height: number): this

  /** Lay out the element and its descendants now, rather than on the next layout pass. */
  updateLayout(): this

  readonly desiredSize: Size
}

declare class WinUIUIElement<M extends Record<keyof M, unknown[]> = WinUIUIElement.Events> {
  protected constructor()
}

declare namespace WinUIUIElement {
  export interface Events {
    pointerPressed: [args: WinUIPointerRoutedEventArgs]
    pointerReleased: [args: WinUIPointerRoutedEventArgs]
    pointerMoved: [args: WinUIPointerRoutedEventArgs]
    pointerCanceled: [args: WinUIPointerRoutedEventArgs]
    gotFocus: [args: WinUIRoutedEventArgs]
    lostFocus: [args: WinUIRoutedEventArgs]
    keyDown: [args: WinUIKeyRoutedEventArgs]
  }
}

export = WinUIUIElement
