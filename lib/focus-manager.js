const binding = require('../binding')
const { adopt } = require('./handle')

module.exports = exports = class WinUIFocusManager {
  constructor() {
    throw new TypeError('FocusManager cannot be constructed')
  }

  static tryMoveFocus(focusNavigationDirection, ...rest) {
    return binding.focusManagerTryMoveFocus(
      focusNavigationDirection,
      ...rest
        .slice(0, 1)
        .map((focusNavigationOptions) => adopt(focusNavigationOptions, 'focusNavigationOptions'))
    )
  }
}
