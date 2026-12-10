import WinUIObject = require('./object')

/** The args of the `changed` event of a XAML root, as `XamlRootChangedEventArgs`. */
interface WinUIXamlRootChangedEventArgs extends WinUIObject {}

declare class WinUIXamlRootChangedEventArgs {
  protected constructor()
}

export = WinUIXamlRootChangedEventArgs
