const binding = require('../binding')

module.exports = exports = function wrap(Class, tag) {
  if (tag === null) return null

  return binding.wrapper(tag) || specific(Class, tag)._wrap(tag)
}

// An object is wrapped as the most specific class that is bound, going by its
// runtime class, unless that is not a `Class`.
function specific(Class, tag) {
  const name = binding.runtimeClass(tag)

  if (name === null) return Class

  // Required here, as every class requires this module.
  const Specific = require('../index')[name]

  return Specific.prototype instanceof Class ? Specific : Class
}
