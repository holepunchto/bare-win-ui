import WinUIObject = require('./object')

/** The result of installing a package, as a `DeploymentResult`. */
interface WinUIDeploymentResult extends WinUIObject {
  readonly errorText: string

  /** The `HRESULT` of the failure, or 0. */
  readonly extendedErrorCode: number

  /** Whether the package was registered. */
  readonly isRegistered: boolean
}

declare class WinUIDeploymentResult {
  protected constructor()
}

export = WinUIDeploymentResult
