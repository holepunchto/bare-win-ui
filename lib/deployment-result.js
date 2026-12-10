const binding = require('../binding')
const WinUIObject = require('./object')

module.exports = exports = class WinUIDeploymentResult extends WinUIObject {
  get errorText() {
    return binding.deploymentResultErrorText(this._tag)
  }

  get extendedErrorCode() {
    return binding.deploymentResultExtendedErrorCode(this._tag)
  }

  get isRegistered() {
    return binding.deploymentResultIsRegistered(this._tag)
  }
}
