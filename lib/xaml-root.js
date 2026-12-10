const binding = require('../binding')
const wrap = require('./wrap')
const WinUIObject = require('./object')
const events = require('./events')
const WinUIContentIslandEnvironment = require('./content-island-environment')
const WinUIXamlRootChangedEventArgs = require('./xaml-root-changed-event-args')

module.exports = exports = class WinUIXamlRoot extends WinUIObject {
  static _events = events.declare(binding.xamlRootListen, {
    changed: WinUIXamlRootChangedEventArgs
  })

  get content() {
    return wrap(require('./ui-element'), binding.xamlRootContent(this._tag))
  }

  get size() {
    return binding.xamlRootSize(this._tag)
  }

  get rasterizationScale() {
    return binding.xamlRootRasterizationScale(this._tag)
  }

  get contentIslandEnvironment() {
    return wrap(WinUIContentIslandEnvironment, binding.xamlRootContentIslandEnvironment(this._tag))
  }

  get isHostVisible() {
    return binding.xamlRootIsHostVisible(this._tag)
  }
}
