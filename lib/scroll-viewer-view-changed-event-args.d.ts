import WinUIObject = require('./object')

/** The args of the `viewChanged` event of a scroll viewer, as `ScrollViewerViewChangedEventArgs`. */
interface WinUIScrollViewerViewChangedEventArgs extends WinUIObject {
  /** Whether the view is still moving. */
  readonly isIntermediate: boolean
}

declare class WinUIScrollViewerViewChangedEventArgs {
  constructor()
}

export = WinUIScrollViewerViewChangedEventArgs
