const binding = require('../binding')
const wrap = require('./wrap')
const CoreWebView2Settings = require('./core-web-view2-settings')
const FrameworkElement = require('./framework-element')
const uri = require('./uri')
const { validateNoNullBytes } = require('./validate')

module.exports = exports = class WinUIWebView2 extends FrameworkElement {
  _init() {
    const tag = binding.webView2Init()

    this._ready = binding.webView2EnsureCoreWebView2Async(tag)

    return tag
  }

  get source() {
    return uri.to(binding.webView2Source(this._tag))
  }

  set source(value) {
    binding.webView2Source(this._tag, uri.from(value, 'source'))
  }

  get settings() {
    return wrap(CoreWebView2Settings, binding.webView2Settings(this._tag))
  }

  ready() {
    this._ready ??= binding.webView2EnsureCoreWebView2Async(this._tag)

    return this._ready
  }

  async navigate(value) {
    const href = uri.from(value, 'uri')

    await this.ready()

    binding.webView2Navigate(this._tag, href)
  }

  async navigateToString(htmlContent) {
    validateNoNullBytes(htmlContent, 'htmlContent')

    await this.ready()

    binding.webView2NavigateToString(this._tag, htmlContent)
  }

  async openDevToolsWindow() {
    await this.ready()

    binding.webView2OpenDevToolsWindow(this._tag)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIWebView2 },

      source: this.source
    }
  }
}
