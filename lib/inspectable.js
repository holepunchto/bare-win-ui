const { adopt } = require('./handle')
const wrap = require('./wrap')

// A value typed as `Object` crosses as itself, unless it is an object, which
// crosses as an array holding its tag so that it is not mistaken for a number.
exports.box = function box(value, name) {
  return typeof value === 'object' && value !== null ? [adopt(value, name)] : value
}

exports.unbox = function unbox(value) {
  if (Array.isArray(value)) return wrap(require('./object'), value[0])

  return value
}
