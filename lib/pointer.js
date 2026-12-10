const binding = require('../binding')
const WinUIObject = require('./object')

module.exports = exports = class WinUIPointer extends WinUIObject {
  get pointerId() {
    return binding.pointerPointerId(this._tag)
  }

  get pointerDeviceType() {
    return binding.pointerPointerDeviceType(this._tag)
  }

  get isInContact() {
    return binding.pointerIsInContact(this._tag)
  }

  get isInRange() {
    return binding.pointerIsInRange(this._tag)
  }
}
