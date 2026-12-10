import { Wrapper } from 'bare-winrt-registry'
import { Rect } from './structs'
import WinUIAppWindow = require('./app-window')
import WinUIObject = require('./object')
import WinUIUIElement = require('./ui-element')
import WinUIWindowSizeChangedEventArgs = require('./window-size-changed-event-args')

/** A window, as a `Window`. */
interface WinUIWindow extends WinUIObject<WinUIWindow.Events> {
  title: string

  /** The element the window shows. */
  get content(): WinUIUIElement | null
  set content(value: Wrapper | null)

  /** The client area of the window. */
  readonly bounds: Rect

  /** The window as the system sees it, in physical pixels. Resize the window through it. */
  readonly appWindow: WinUIAppWindow | null

  /** Show the window and bring it to the front. */
  activate(): this

  close(): this
}

declare class WinUIWindow {
  constructor()
}

declare namespace WinUIWindow {
  export interface Events {
    sizeChanged: [args: WinUIWindowSizeChangedEventArgs]
  }
}

export = WinUIWindow
