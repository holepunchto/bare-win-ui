const binding = require('../binding')
const wrap = require('./wrap')
const WinUIObject = require('./object')

module.exports = exports = class WinUIDataPackage extends WinUIObject {
  _init() {
    return binding.dataPackageInit()
  }

  setText(value) {
    binding.dataPackageSetText(this._tag, value)

    return this
  }

  get requestedOperation() {
    return binding.dataPackageRequestedOperation(this._tag)
  }

  set requestedOperation(value) {
    binding.dataPackageRequestedOperation(this._tag, value)
  }

  getView() {
    const WinUIDataPackageView = require('./data-package-view')

    return wrap(WinUIDataPackageView, binding.dataPackageGetView(this._tag))
  }
}
