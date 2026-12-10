import { Color } from './structs'
import WinUICompositionBrush = require('./composition-brush')

/** A brush that paints one colour, as a `CompositionColorBrush`. */
interface WinUICompositionColorBrush extends WinUICompositionBrush {
  color: Color
}

declare class WinUICompositionColorBrush {
  protected constructor()
}

export = WinUICompositionColorBrush
