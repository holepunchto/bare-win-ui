import WinUIControl = require('./control')
import WinUIFrameworkElement = require('./framework-element')
import WinUIRoutedEventArgs = require('./routed-event-args')

/** A box for entering a password, as a `PasswordBox`. */
interface WinUIPasswordBox extends WinUIControl<WinUIPasswordBox.Events> {
  /** Whether the user can show the password, as a `PasswordRevealMode` value. */
  passwordRevealMode: number

  password: string

  /** Text shown while the box is empty. */
  placeholderText: string
}

declare class WinUIPasswordBox {
  constructor()
}

declare namespace WinUIPasswordBox {
  export interface Events extends WinUIFrameworkElement.Events {
    passwordChanged: [args: WinUIRoutedEventArgs]
  }
}

export = WinUIPasswordBox
