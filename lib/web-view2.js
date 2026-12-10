const binding = require('../binding')
const wrap = require('./wrap')
const CoreWebView2 = require('./core-web-view2')
const FrameworkElement = require('./framework-element')
const uri = require('./uri')
const { validateNoNullBytes } = require('./validate')

module.exports = exports = class WinUIWebView2 extends FrameworkElement {
  _init() {
    return binding.webView2Init()
  }

  get coreWebView2() {
    return wrap(CoreWebView2, binding.webView2CoreWebView2(this._tag))
  }

  get source() {
    return uri.to(binding.webView2Source(this._tag))
  }

  set source(value) {
    binding.webView2Source(this._tag, uri.from(value, 'source'))
  }

  ensureCoreWebView2Async() {
    return binding.webView2EnsureCoreWebView2Async(this._tag)
  }

  navigateToString(htmlContent) {
    validateNoNullBytes(htmlContent, 'htmlContent')

    binding.webView2NavigateToString(this._tag, htmlContent)

    return this
  }

  reload() {
    binding.webView2Reload(this._tag)

    return this
  }

  goBack() {
    binding.webView2GoBack(this._tag)

    return this
  }

  goForward() {
    binding.webView2GoForward(this._tag)

    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIWebView2 },

      source: this.source
    }
  }
}
