import { Inspectable, InspectableInput } from './structs'
import WinUIControl = require('./control')
import WinUIFrameworkElement = require('./framework-element')

/** A control that shows one piece of content, as a `ContentControl`. */
interface WinUIContentControl<
  M extends Record<keyof M, unknown[]> = WinUIFrameworkElement.Events
> extends WinUIControl<M> {
  /** What the control shows, such as an element or a string. */
  get content(): Inspectable
  set content(value: InspectableInput)
}

declare class WinUIContentControl<
  M extends Record<keyof M, unknown[]> = WinUIFrameworkElement.Events
> {
  constructor()
}

export = WinUIContentControl
