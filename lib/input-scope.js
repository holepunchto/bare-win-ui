const binding = require('../binding')
const wrap = require('./wrap')
const DependencyObject = require('./dependency-object')
const InputScopeNameVector = require('./input-scope-name-vector')

module.exports = exports = class WinUIInputScope extends DependencyObject {
  _init() {
    return binding.inputScopeInit()
  }

  get names() {
    return wrap(InputScopeNameVector, binding.inputScopeNames(this._tag))
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WinUIInputScope }
    }
  }
}
