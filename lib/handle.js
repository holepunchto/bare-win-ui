const binding = require('../binding')
const registry = require('bare-winrt-registry')

// Only `null` stands for no object, so a value that was left out is an error.
exports.adopt = function adopt(object, name) {
  if (object === undefined) {
    throw new TypeError(`Expected '${name}' to be an object or null`)
  }

  return registry.adopt(binding, object, name)
}
