const binding = require('../binding')
const { adopt } = require('./handle')
const uri = require('./uri')
const wrap = require('./wrap')
const WinUIObject = require('./object')
const WinUIDeploymentResult = require('./deployment-result')

module.exports = exports = class WinUIPackageManager extends WinUIObject {
  _init() {
    return binding.packageManagerInit()
  }

  addPackageByUriAsync(packageUri, options, progress) {
    return binding
      .packageManagerAddPackageByUriAsync(
        this._tag,
        uri.from(packageUri, 'packageUri'),
        adopt(options, 'options'),
        progress
      )
      .then((result) => wrap(WinUIDeploymentResult, result))
  }
}
