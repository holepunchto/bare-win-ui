const { validateNoNullBytes } = require('./validate')

// A `Uri` is taken as a `URL` or a string, which WinRT parses, and is given
// back as a `URL`.
exports.from = function from(value, name) {
  if (value instanceof URL) value = value.href

  validateNoNullBytes(value, name)

  return value
}

exports.to = function to(value) {
  return value === null ? null : new URL(value)
}
