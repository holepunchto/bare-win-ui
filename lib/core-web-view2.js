const binding = require('../binding')
const wrap = require('./wrap')
const CoreWebView2Settings = require('./core-web-view2-settings')
const WinUIObject = require('./object')
const { validateNoNullBytes } = require('./validate')

module.exports = exports = class WinUICoreWebView2 extends WinUIObject {
  get settings() {
    return wrap(CoreWebView2Settings, binding.coreWebView2Settings(this._tag))
  }

  navigate(uri) {
    validateNoNullBytes(uri, 'uri')

    binding.coreWebView2Navigate(this._tag, uri)

    return this
  }

  navigateToString(htmlContent) {
    validateNoNullBytes(htmlContent, 'htmlContent')

    binding.coreWebView2NavigateToString(this._tag, htmlContent)

    return this
  }

  openDevToolsWindow() {
    binding.coreWebView2OpenDevToolsWindow(this._tag)

    return this
  }
}
