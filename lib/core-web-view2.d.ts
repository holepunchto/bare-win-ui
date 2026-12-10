import WinUICoreWebView2Settings = require('./core-web-view2-settings')
import WinUIObject = require('./object')

/** The browser of a web view, as `CoreWebView2`. */
interface WinUICoreWebView2 extends WinUIObject {
  readonly settings: WinUICoreWebView2Settings

  navigate(uri: string): this

  /** Load `htmlContent` as the page. */
  navigateToString(htmlContent: string): this

  openDevToolsWindow(): this
}

declare class WinUICoreWebView2 {
  protected constructor()
}

export = WinUICoreWebView2
