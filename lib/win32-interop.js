const binding = require('../binding')

module.exports = exports = class WinUIWin32Interop {
  constructor() {
    throw new TypeError('Win32Interop cannot be constructed')
  }

  static getWindowFromWindowId(id) {
    return binding.win32InteropGetWindowFromWindowId(id)
  }

  static getWindowIdFromWindow(hwnd) {
    return binding.win32InteropGetWindowIdFromWindow(hwnd)
  }
}
