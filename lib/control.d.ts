import { Wrapper } from 'bare-winrt-registry'
import { CornerRadius, Thickness } from './structs'
import WinUIBrush = require('./brush')
import WinUIDependencyObject = require('./dependency-object')
import WinUIFrameworkElement = require('./framework-element')

/** The base of the interactive controls, as a `Control`. */
interface WinUIControl<
  M extends Record<keyof M, unknown[]> = WinUIFrameworkElement.Events
> extends WinUIFrameworkElement<M> {
  isEnabled: boolean

  get background(): WinUIBrush | null
  set background(value: Wrapper | null)

  get borderBrush(): WinUIBrush | null
  set borderBrush(value: Wrapper | null)

  /** The brush the content is drawn with, such as the text. */
  get foreground(): WinUIBrush | null
  set foreground(value: Wrapper | null)

  borderThickness: Thickness

  /** The space inside the control. */
  padding: Thickness

  /** A `HorizontalAlignment` value. */
  horizontalContentAlignment: number

  /** A `VerticalAlignment` value. */
  verticalContentAlignment: number

  cornerRadius: CornerRadius

  /** The part of the control template called `childName`, or `null`. */
  getTemplateChild(childName: string): WinUIDependencyObject | null
}

declare class WinUIControl<M extends Record<keyof M, unknown[]> = WinUIFrameworkElement.Events> {
  protected constructor()
}

export = WinUIControl
