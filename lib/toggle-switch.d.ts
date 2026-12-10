import { Inspectable, InspectableInput } from './structs'
import WinUIControl = require('./control')
import WinUIFrameworkElement = require('./framework-element')
import WinUIRoutedEventArgs = require('./routed-event-args')

/** An on and off switch, as a `ToggleSwitch`. */
interface WinUIToggleSwitch extends WinUIControl<WinUIToggleSwitch.Events> {
  isOn: boolean

  /** What is shown beside the switch while it is on, in place of "On". */
  get onContent(): Inspectable
  set onContent(value: InspectableInput)

  /** What is shown beside the switch while it is off, in place of "Off". */
  get offContent(): Inspectable
  set offContent(value: InspectableInput)
}

declare class WinUIToggleSwitch {
  constructor()
}

declare namespace WinUIToggleSwitch {
  export interface Events extends WinUIFrameworkElement.Events {
    /** `isOn` changed, whether the user or the program changed it. */
    toggled: [args: WinUIRoutedEventArgs]
  }
}

export = WinUIToggleSwitch
