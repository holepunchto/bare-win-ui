import WinUICoreWebView2 = require('./core-web-view2')
import WinUIFrameworkElement = require('./framework-element')

/** An element that shows web content with WebView2, as a `WebView2`. */
interface WinUIWebView2 extends WinUIFrameworkElement {
  /** The browser of the web view, or `null` until it has started. */
  readonly coreWebView2: WinUICoreWebView2 | null

  /** The current address, or `null`. Setting it navigates. */
  get source(): URL | null
  set source(value: URL | string | null)

  /** Start the web view, if it has not started, and resolve once it has. */
  ensureCoreWebView2Async(): Promise<void>

  /** Load `htmlContent` as the page. */
  navigateToString(htmlContent: string): this

  reload(): this

  goBack(): this

  goForward(): this
}

declare class WinUIWebView2 {
  constructor()
}

export = WinUIWebView2
