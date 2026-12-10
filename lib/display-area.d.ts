import { RectInt32 } from './structs'
import WinUIObject = require('./object')

/** A display, in physical pixels, as a `DisplayArea`. */
interface WinUIDisplayArea extends WinUIObject {
  readonly outerBounds: RectInt32

  /** The bounds without the taskbar. */
  readonly workArea: RectInt32

  readonly isPrimary: boolean
}

declare class WinUIDisplayArea {
  protected constructor()

  static readonly primary: WinUIDisplayArea | null

  /** The display a window is on, with `displayAreaFallback` as a `DisplayAreaFallback` value. */
  static getFromWindowId(windowId: bigint, displayAreaFallback: number): WinUIDisplayArea | null
}

export = WinUIDisplayArea
