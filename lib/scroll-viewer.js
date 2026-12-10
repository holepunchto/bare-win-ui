const binding = require('../binding')
const events = require('./events')
const ContentControl = require('./content-control')
const ScrollViewerViewChangedEventArgs = require('./scroll-viewer-view-changed-event-args')

module.exports = exports = class WinUIScrollViewer extends ContentControl {
  static _events = {
    ...ContentControl._events,
    ...events.declare(binding.scrollViewerListen, {
      viewChanged: ScrollViewerViewChangedEventArgs
    })
  }

  _init() {
    return binding.scrollViewerInit()
  }

  get horizontalOffset() {
    return binding.scrollViewerHorizontalOffset(this._tag)
  }

  get verticalOffset() {
    return binding.scrollViewerVerticalOffset(this._tag)
  }

  get extentWidth() {
    return binding.scrollViewerExtentWidth(this._tag)
  }

  get extentHeight() {
    return binding.scrollViewerExtentHeight(this._tag)
  }

  get viewportWidth() {
    return binding.scrollViewerViewportWidth(this._tag)
  }

  get viewportHeight() {
    return binding.scrollViewerViewportHeight(this._tag)
  }

  get scrollableWidth() {
    return binding.scrollViewerScrollableWidth(this._tag)
  }

  get scrollableHeight() {
    return binding.scrollViewerScrollableHeight(this._tag)
  }

  get horizontalScrollMode() {
    return binding.scrollViewerHorizontalScrollMode(this._tag)
  }

  set horizontalScrollMode(mode) {
    binding.scrollViewerHorizontalScrollMode(this._tag, mode)
  }

  get verticalScrollMode() {
    return binding.scrollViewerVerticalScrollMode(this._tag)
  }

  set verticalScrollMode(mode) {
    binding.scrollViewerVerticalScrollMode(this._tag, mode)
  }

  get horizontalScrollBarVisibility() {
    return binding.scrollViewerHorizontalScrollBarVisibility(this._tag)
  }

  set horizontalScrollBarVisibility(visibility) {
    binding.scrollViewerHorizontalScrollBarVisibility(this._tag, visibility)
  }

  get verticalScrollBarVisibility() {
    return binding.scrollViewerVerticalScrollBarVisibility(this._tag)
  }

  set verticalScrollBarVisibility(visibility) {
    binding.scrollViewerVerticalScrollBarVisibility(this._tag, visibility)
  }

  changeView(horizontalOffset, verticalOffset, zoomFactor, ...rest) {
    return binding.scrollViewerChangeView(
      this._tag,
      horizontalOffset,
      verticalOffset,
      zoomFactor,
      ...rest.slice(0, 1)
    )
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIScrollViewer }
    }
  }
}
