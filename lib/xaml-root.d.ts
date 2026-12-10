import { Size } from './structs'
import WinUIContentIslandEnvironment = require('./content-island-environment')
import WinUIObject = require('./object')
import WinUIUIElement = require('./ui-element')
import WinUIXamlRootChangedEventArgs = require('./xaml-root-changed-event-args')

/** What elements are drawn into, as a `XamlRoot`. */
interface WinUIXamlRoot extends WinUIObject<WinUIXamlRoot.Events> {
  /** The root element of the tree. */
  readonly content: WinUIUIElement | null

  readonly size: Size

  /** How many physical pixels there are per device independent pixel. */
  readonly rasterizationScale: number

  /** What the content is hosted in, including the window it is in. */
  readonly contentIslandEnvironment: WinUIContentIslandEnvironment | null

  readonly isHostVisible: boolean
}

declare class WinUIXamlRoot {
  protected constructor()
}

declare namespace WinUIXamlRoot {
  export interface Events {
    /** The size, scale or visibility changed, for example because the window moved to another display. */
    changed: [args: WinUIXamlRootChangedEventArgs]
  }
}

export = WinUIXamlRoot
