import WinUIContentControl = require('./content-control')
import WinUIFrameworkElement = require('./framework-element')
import WinUIScrollViewerViewChangedEventArgs = require('./scroll-viewer-view-changed-event-args')

/** An element that scrolls its content, as a `ScrollViewer`. */
interface WinUIScrollViewer extends WinUIContentControl<WinUIScrollViewer.Events> {
  readonly horizontalOffset: number

  readonly verticalOffset: number

  readonly extentWidth: number

  readonly extentHeight: number

  readonly viewportWidth: number

  readonly viewportHeight: number

  readonly scrollableWidth: number

  readonly scrollableHeight: number

  /** A `ScrollMode` value. */
  horizontalScrollMode: number

  /** A `ScrollMode` value. */
  verticalScrollMode: number

  /** A `ScrollBarVisibility` value. */
  horizontalScrollBarVisibility: number

  /** A `ScrollBarVisibility` value. */
  verticalScrollBarVisibility: number

  /** Scroll and zoom. Pass `null` to leave an offset or the zoom as it is. Returns whether it worked. */
  changeView(
    horizontalOffset: number | null,
    verticalOffset: number | null,
    zoomFactor: number | null
  ): boolean
  changeView(
    horizontalOffset: number | null,
    verticalOffset: number | null,
    zoomFactor: number | null,
    disableAnimation: boolean
  ): boolean
}

declare class WinUIScrollViewer {
  constructor()
}

declare namespace WinUIScrollViewer {
  export interface Events extends WinUIFrameworkElement.Events {
    /** The view scrolled. Read the offsets from the viewer. */
    viewChanged: [args: WinUIScrollViewerViewChangedEventArgs]
  }
}

export = WinUIScrollViewer
