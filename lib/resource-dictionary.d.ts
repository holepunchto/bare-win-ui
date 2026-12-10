import { Inspectable, InspectableInput } from './structs'
import WinUIDependencyObject = require('./dependency-object')

/** Resources looked up by key, as a `ResourceDictionary`. */
interface WinUIResourceDictionary extends WinUIDependencyObject {
  readonly size: number

  /** The value of `key`. Throws if there is none. */
  lookup(key: InspectableInput): Inspectable

  hasKey(key: InspectableInput): boolean

  /** Set `key` to `value`. Returns whether it replaced a value. */
  insert(key: InspectableInput, value: InspectableInput): boolean

  remove(key: InspectableInput): this

  clear(): this
}

declare class WinUIResourceDictionary {
  constructor()
}

export = WinUIResourceDictionary
