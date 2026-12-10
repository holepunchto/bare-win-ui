const binding = require('../binding')
const WinUIObject = require('./object')

module.exports = exports = class WinUIAddPackageOptions extends WinUIObject {
  _init() {
    return binding.addPackageOptionsInit()
  }

  get forceAppShutdown() {
    return binding.addPackageOptionsForceAppShutdown(this._tag)
  }

  set forceAppShutdown(value) {
    binding.addPackageOptionsForceAppShutdown(this._tag, value)
  }

  get deferRegistrationWhenPackagesAreInUse() {
    return binding.addPackageOptionsDeferRegistrationWhenPackagesAreInUse(this._tag)
  }

  set deferRegistrationWhenPackagesAreInUse(value) {
    binding.addPackageOptionsDeferRegistrationWhenPackagesAreInUse(this._tag, value)
  }
}
