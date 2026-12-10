import { Color } from './structs'
import WinUIBrush = require('./brush')

/** A brush that paints one colour, as a `SolidColorBrush`. */
interface WinUISolidColorBrush extends WinUIBrush {
  color: Color
}

declare class WinUISolidColorBrush {
  constructor()
  constructor(color: Color)
}

export = WinUISolidColorBrush
