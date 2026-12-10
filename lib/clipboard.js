const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const WinUIDataPackageView = require('./data-package-view')

module.exports = exports = class WinUIClipboard {
  constructor() {
    throw new TypeError('Clipboard cannot be constructed')
  }

  static getContent() {
    return wrap(WinUIDataPackageView, binding.clipboardGetContent())
  }

  static setContent(content) {
    binding.clipboardSetContent(adopt(content, 'content'))
    return this
  }

  static clear() {
    binding.clipboardClear()
    return this
  }

  static flush() {
    binding.clipboardFlush()
    return this
  }
}
