import WinUIObject = require('./object')

/** A Win2D device, as a `CanvasDevice`. */
interface WinUICanvasDevice extends WinUIObject {}

declare class WinUICanvasDevice {
  constructor()
  constructor(forceSoftwareRenderer: boolean)

  /** The device that is shared by the whole app. */
  static getSharedDevice(): WinUICanvasDevice | null
}

export = WinUICanvasDevice
