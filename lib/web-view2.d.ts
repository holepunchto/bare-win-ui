import WinUICoreWebView2Settings = require('./core-web-view2-settings')
import WinUIFrameworkElement = require('./framework-element')

/**
 * An element that shows web content with WebView2, as a `WebView2`. It also has the members of its
 * `CoreWebView2`, which it starts when it is constructed.
 */
interface WinUIWebView2 extends WinUIFrameworkElement {
  /** The current address, or `null`. Setting it navigates. */
  get source(): URL | null
  set source(value: URL | string | null)

  /** The settings of the web view, or `null` until `ready()` resolves. */
  readonly settings: WinUICoreWebView2Settings | null

  /** Resolve once the web view has started. */
  ready(): Promise<void>

  /** Load `uri`, once the web view has started. */
  navigate(uri: URL | string): Promise<void>

  /** Load `htmlContent` as the page, once the web view has started. */
  navigateToString(htmlContent: string): Promise<void>

  openDevToolsWindow(): Promise<void>
}

declare class WinUIWebView2 {
  constructor()
}

export = WinUIWebView2
