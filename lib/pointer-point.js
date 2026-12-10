const binding = require('../binding')
const WinUIObject = require('./object')

module.exports = exports = class WinUIPointerPoint extends WinUIObject {
  get position() {
    return binding.pointerPointPosition(this._tag)
  }

  get pointerId() {
    return binding.pointerPointPointerId(this._tag)
  }

  get pointerDeviceType() {
    return binding.pointerPointPointerDeviceType(this._tag)
  }

  get isInContact() {
    return binding.pointerPointIsInContact(this._tag)
  }

  get frameId() {
    return binding.pointerPointFrameId(this._tag)
  }

  get timestamp() {
    return binding.pointerPointTimestamp(this._tag)
  }
}
