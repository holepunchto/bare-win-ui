const binding = require('../binding')

let formats = null

function format(name) {
  if (formats === null) formats = binding.standardDataFormats()

  return formats[name]
}

module.exports = exports = class WinUIStandardDataFormats {
  constructor() {
    throw new TypeError('StandardDataFormats cannot be constructed')
  }

  static get text() {
    return format('text')
  }

  static get uri() {
    return format('uri')
  }

  static get html() {
    return format('html')
  }

  static get rtf() {
    return format('rtf')
  }

  static get bitmap() {
    return format('bitmap')
  }

  static get storageItems() {
    return format('storageItems')
  }

  static get webLink() {
    return format('webLink')
  }

  static get applicationLink() {
    return format('applicationLink')
  }

  static get userActivityJsonArray() {
    return format('userActivityJsonArray')
  }
}
