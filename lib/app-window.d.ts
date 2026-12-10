import { PointInt32, SizeInt32 } from './structs'
import WinUIObject = require('./object')

/** A window as the system sees it, in physical pixels, as an `AppWindow`. */
interface WinUIAppWindow extends WinUIObject {
  /** The `WindowId` the system knows the window by. */
  readonly id: bigint

  /** The size of the whole window. */
  readonly size: SizeInt32

  /** The size of the client area of the window. */
  readonly clientSize: SizeInt32

  readonly position: PointInt32

  readonly isVisible: boolean

  show(): this
  show(activateWindow: boolean): this

  hide(): this

  /** Resize the whole window. */
  resize(width: number, height: number): this

  /** Resize the client area of the window. */
  resizeClient(width: number, height: number): this
}

declare class WinUIAppWindow {
  protected constructor()
}

export = WinUIAppWindow
