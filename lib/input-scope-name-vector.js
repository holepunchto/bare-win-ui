const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const WinUIObject = require('./object')

// The `IVector<InputScopeName>` that an `InputScope` hands out as its names,
// which has no runtime class of its own.
module.exports = exports = class WinUIInputScopeNameVector extends WinUIObject {
  get size() {
    return binding.inputScopeNameVectorSize(this._tag)
  }

  getAt(index) {
    return wrap(require('./input-scope-name'), binding.inputScopeNameVectorGetAt(this._tag, index))
  }

  indexOf(value) {
    const index = binding.inputScopeNameVectorIndexOf(this._tag, adopt(value, 'value'))

    return index === null ? null : { index }
  }

  append(value) {
    binding.inputScopeNameVectorAppend(this._tag, adopt(value, 'value'))
    return this
  }

  insertAt(index, value) {
    binding.inputScopeNameVectorInsertAt(this._tag, index, adopt(value, 'value'))
    return this
  }

  removeAt(index) {
    binding.inputScopeNameVectorRemoveAt(this._tag, index)
    return this
  }

  clear() {
    binding.inputScopeNameVectorClear(this._tag)
    return this
  }
}
