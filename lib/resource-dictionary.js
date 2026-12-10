const binding = require('../binding')
const { box, unbox } = require('./inspectable')
const DependencyObject = require('./dependency-object')

module.exports = exports = class WinUIResourceDictionary extends DependencyObject {
  _init() {
    return binding.resourceDictionaryInit()
  }

  get size() {
    return binding.resourceDictionarySize(this._tag)
  }

  lookup(key) {
    return unbox(binding.resourceDictionaryLookup(this._tag, box(key, 'key')))
  }

  hasKey(key) {
    return binding.resourceDictionaryHasKey(this._tag, box(key, 'key'))
  }

  insert(key, value) {
    return binding.resourceDictionaryInsert(this._tag, box(key, 'key'), box(value, 'value'))
  }

  remove(key) {
    binding.resourceDictionaryRemove(this._tag, box(key, 'key'))

    return this
  }

  clear() {
    binding.resourceDictionaryClear(this._tag)

    return this
  }
}
