/** Converts between Win32 and WinUI window identifiers, as `Win32Interop`. Every member is static. */
declare class WinUIWin32Interop {
  protected constructor()

  /** The `HWND` of the window with the `WindowId` `id`, or `0n` if there is none. */
  static getWindowFromWindowId(id: bigint): bigint

  /** The `WindowId` of the window with the `HWND` `hwnd`, or `0n` if there is none. */
  static getWindowIdFromWindow(hwnd: bigint): bigint
}

export = WinUIWin32Interop
