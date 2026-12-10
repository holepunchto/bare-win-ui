import { Point } from './structs'
import WinUIObject = require('./object')

/** Where a pointer is and what state it is in, as a `PointerPoint`. */
interface WinUIPointerPoint extends WinUIObject {
  readonly position: Point

  readonly pointerId: number

  /** A `PointerDeviceType` value. */
  readonly pointerDeviceType: number

  /** Whether the pointer is pressed. */
  readonly isInContact: boolean

  readonly frameId: number

  /** When the input happened, in microseconds. */
  readonly timestamp: number
}

declare class WinUIPointerPoint {
  protected constructor()
}

export = WinUIPointerPoint
