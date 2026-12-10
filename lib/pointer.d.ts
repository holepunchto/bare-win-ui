import WinUIObject = require('./object')

/** A pointer, such as a mouse, pen or finger, as a `Pointer`. */
interface WinUIPointer extends WinUIObject {
  readonly pointerId: number

  /** A `PointerDeviceType` value. */
  readonly pointerDeviceType: number

  /** Whether the pointer is pressed. */
  readonly isInContact: boolean

  /** Whether the pointer is in range of the element. */
  readonly isInRange: boolean
}

declare class WinUIPointer {
  protected constructor()
}

export = WinUIPointer
