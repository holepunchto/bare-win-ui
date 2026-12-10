import { Wrapper } from 'bare-winrt-registry'

/** Moves the focus between elements, as `FocusManager`. Every member is static. */
declare class WinUIFocusManager {
  protected constructor()

  /**
   * Move the focus in `focusNavigationDirection`, a `FocusNavigationDirection` value, optionally
   * with `FindNextElementOptions`. Returns whether it moved.
   */
  static tryMoveFocus(focusNavigationDirection: number): boolean
  static tryMoveFocus(focusNavigationDirection: number, focusNavigationOptions: Wrapper): boolean
}

export = WinUIFocusManager
