const binding = require('../binding')
const WinUIObject = require('./object')

module.exports = exports = class WinUIDataPackageView extends WinUIObject {
  get requestedOperation() {
    return binding.dataPackageViewRequestedOperation(this._tag)
  }

  contains(formatId) {
    return binding.dataPackageViewContains(this._tag, formatId)
  }

  getTextAsync() {
    return binding.dataPackageViewGetTextAsync(this._tag)
  }
}
