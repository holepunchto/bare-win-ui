import { Wrapper } from 'bare-winrt-registry'
import { DeploymentProgress } from './structs'
import WinUIDeploymentResult = require('./deployment-result')
import WinUIObject = require('./object')

/** Installs app packages, as a `PackageManager`. */
interface WinUIPackageManager extends WinUIObject {
  /**
   * Install the package at `packageUri` with `AddPackageOptions`. `progress` is called with each
   * progress update, unless it is `null`.
   */
  addPackageByUriAsync(
    packageUri: URL | string,
    options: Wrapper,
    progress: ((progress: DeploymentProgress) => void) | null
  ): Promise<WinUIDeploymentResult | null>
}

declare class WinUIPackageManager {
  constructor()
}

export = WinUIPackageManager
