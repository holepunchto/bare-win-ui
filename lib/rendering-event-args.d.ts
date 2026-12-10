import WinUIObject = require('./object')

/** The args of the `rendering` event of `CompositionTarget`, as `RenderingEventArgs`. */
interface WinUIRenderingEventArgs extends WinUIObject {
  /** When the frame is rendered, in milliseconds. */
  readonly renderingTime: number
}

declare class WinUIRenderingEventArgs {
  protected constructor()
}

export = WinUIRenderingEventArgs
