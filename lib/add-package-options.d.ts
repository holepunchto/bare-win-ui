import WinUIObject = require('./object')

/** Options for installing a package, as `AddPackageOptions`. */
interface WinUIAddPackageOptions extends WinUIObject {
  /** Whether to shut down the apps of the package if they are running. */
  forceAppShutdown: boolean

  /** Whether to wait with registering the package until its apps are no longer running. */
  deferRegistrationWhenPackagesAreInUse: boolean
}

declare class WinUIAddPackageOptions {
  constructor()
}

export = WinUIAddPackageOptions
