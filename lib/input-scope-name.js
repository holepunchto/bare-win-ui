const binding = require('../binding')
const DependencyObject = require('./dependency-object')

module.exports = exports = class WinUIInputScopeName extends DependencyObject {
  _init(...args) {
    return binding.inputScopeNameInit(...args.slice(0, 1))
  }

  get nameValue() {
    return binding.inputScopeNameNameValue(this._tag)
  }

  set nameValue(value) {
    binding.inputScopeNameNameValue(this._tag, value)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIInputScopeName }
    }
  }
}
