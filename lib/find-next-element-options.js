const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const WinUIObject = require('./object')

module.exports = exports = class WinUIFindNextElementOptions extends WinUIObject {
  _init() {
    return binding.findNextElementOptionsInit()
  }

  get searchRoot() {
    return wrap(require('./dependency-object'), binding.findNextElementOptionsSearchRoot(this._tag))
  }

  set searchRoot(value) {
    binding.findNextElementOptionsSearchRoot(this._tag, adopt(value, 'searchRoot'))
  }
}
