export const ContentDialogButton: {
  readonly None: number
  readonly Primary: number
  readonly Secondary: number
  readonly Close: number
}

export const ContentDialogResult: {
  readonly None: number
  readonly Primary: number
  readonly Secondary: number
}

export const PasswordRevealMode: {
  readonly Peek: number
  readonly Hidden: number
  readonly Visible: number
}

export const ScrollBarVisibility: {
  readonly Disabled: number
  readonly Auto: number
  readonly Hidden: number
  readonly Visible: number
}

export const ScrollMode: {
  readonly Disabled: number
  readonly Enabled: number
  readonly Auto: number
}

export const DispatcherShutdownMode: {
  readonly OnLastWindowClose: number
  readonly OnExplicitShutdown: number
}

export const ElementTheme: {
  readonly Default: number
  readonly Light: number
  readonly Dark: number
}

export const FocusState: {
  readonly Unfocused: number
  readonly Pointer: number
  readonly Keyboard: number
  readonly Programmatic: number
}

export const HorizontalAlignment: {
  readonly Left: number
  readonly Center: number
  readonly Right: number
  readonly Stretch: number
}

export const TextAlignment: {
  readonly Center: number
  readonly Left: number
  readonly Start: number
  readonly Right: number
  readonly End: number
  readonly Justify: number
  readonly DetectFromContent: number
}

export const LineStackingStrategy: {
  readonly MaxHeight: number
  readonly BlockLineHeight: number
  readonly BaselineToBaseline: number
}

export const TextTrimming: {
  readonly None: number
  readonly CharacterEllipsis: number
  readonly WordEllipsis: number
  readonly Clip: number
}

export const TextWrapping: {
  readonly NoWrap: number
  readonly Wrap: number
  readonly WrapWholeWords: number
}

export const VerticalAlignment: {
  readonly Top: number
  readonly Center: number
  readonly Bottom: number
  readonly Stretch: number
}

export const FocusNavigationDirection: {
  readonly Next: number
  readonly Previous: number
  readonly Up: number
  readonly Down: number
  readonly Left: number
  readonly Right: number
  readonly None: number
}

export const InputScopeNameValue: {
  readonly Default: number
  readonly Url: number
  readonly EmailSmtpAddress: number
  readonly PersonalFullName: number
  readonly CurrencyAmountAndSymbol: number
  readonly CurrencyAmount: number
  readonly DateMonthNumber: number
  readonly DateDayNumber: number
  readonly DateYear: number
  readonly Digits: number
  readonly Number: number
  readonly Password: number
  readonly TelephoneNumber: number
  readonly TelephoneCountryCode: number
  readonly TelephoneAreaCode: number
  readonly TelephoneLocalNumber: number
  readonly TimeHour: number
  readonly TimeMinutesOrSeconds: number
  readonly NumberFullWidth: number
  readonly AlphanumericHalfWidth: number
  readonly AlphanumericFullWidth: number
  readonly Hiragana: number
  readonly KatakanaHalfWidth: number
  readonly KatakanaFullWidth: number
  readonly Hanja: number
  readonly HangulHalfWidth: number
  readonly HangulFullWidth: number
  readonly Search: number
  readonly Formula: number
  readonly SearchIncremental: number
  readonly ChineseHalfWidth: number
  readonly ChineseFullWidth: number
  readonly NativeScript: number
  readonly Text: number
  readonly Chat: number
  readonly NameOrPhoneNumber: number
  readonly EmailNameOrAddress: number
  readonly Maps: number
  readonly NumericPassword: number
  readonly NumericPin: number
  readonly AlphanumericPin: number
  readonly FormulaNumber: number
  readonly ChatWithoutEmoji: number
}

export const Stretch: {
  readonly None: number
  readonly Fill: number
  readonly Uniform: number
  readonly UniformToFill: number
}

export const InputSystemCursorShape: {
  readonly Arrow: number
  readonly Cross: number
  readonly Hand: number
  readonly Help: number
  readonly IBeam: number
  readonly SizeAll: number
  readonly SizeNortheastSouthwest: number
  readonly SizeNorthSouth: number
  readonly SizeNorthwestSoutheast: number
  readonly SizeWestEast: number
  readonly UniversalNo: number
  readonly UpArrow: number
  readonly Wait: number
  readonly Pin: number
  readonly Person: number
  readonly AppStarting: number
}

export const PointerDeviceType: {
  readonly Touch: number
  readonly Pen: number
  readonly Mouse: number
  readonly Touchpad: number
}

export const DisplayAreaFallback: {
  readonly None: number
  readonly Primary: number
  readonly Nearest: number
}

export const CanvasArcSize: {
  readonly Small: number
  readonly Large: number
}

export const CanvasFigureLoop: {
  readonly Open: number
  readonly Closed: number
}

export const CanvasSweepDirection: {
  readonly CounterClockwise: number
  readonly Clockwise: number
}

export const DataPackageOperation: {
  readonly None: number
  readonly Copy: number
  readonly Move: number
  readonly Link: number
}

export const DeploymentProgressState: {
  readonly Queued: number
  readonly Processing: number
}

export const VirtualKey: {
  readonly None: number
  readonly LeftButton: number
  readonly RightButton: number
  readonly Cancel: number
  readonly MiddleButton: number
  readonly XButton1: number
  readonly XButton2: number
  readonly Back: number
  readonly Tab: number
  readonly Clear: number
  readonly Enter: number
  readonly Shift: number
  readonly Control: number
  readonly Menu: number
  readonly Pause: number
  readonly CapitalLock: number
  readonly Kana: number
  readonly Hangul: number
  readonly ImeOn: number
  readonly Junja: number
  readonly Final: number
  readonly Hanja: number
  readonly Kanji: number
  readonly ImeOff: number
  readonly Escape: number
  readonly Convert: number
  readonly NonConvert: number
  readonly Accept: number
  readonly ModeChange: number
  readonly Space: number
  readonly PageUp: number
  readonly PageDown: number
  readonly End: number
  readonly Home: number
  readonly Left: number
  readonly Up: number
  readonly Right: number
  readonly Down: number
  readonly Select: number
  readonly Print: number
  readonly Execute: number
  readonly Snapshot: number
  readonly Insert: number
  readonly Delete: number
  readonly Help: number
  readonly Number0: number
  readonly Number1: number
  readonly Number2: number
  readonly Number3: number
  readonly Number4: number
  readonly Number5: number
  readonly Number6: number
  readonly Number7: number
  readonly Number8: number
  readonly Number9: number
  readonly A: number
  readonly B: number
  readonly C: number
  readonly D: number
  readonly E: number
  readonly F: number
  readonly G: number
  readonly H: number
  readonly I: number
  readonly J: number
  readonly K: number
  readonly L: number
  readonly M: number
  readonly N: number
  readonly O: number
  readonly P: number
  readonly Q: number
  readonly R: number
  readonly S: number
  readonly T: number
  readonly U: number
  readonly V: number
  readonly W: number
  readonly X: number
  readonly Y: number
  readonly Z: number
  readonly LeftWindows: number
  readonly RightWindows: number
  readonly Application: number
  readonly Sleep: number
  readonly NumberPad0: number
  readonly NumberPad1: number
  readonly NumberPad2: number
  readonly NumberPad3: number
  readonly NumberPad4: number
  readonly NumberPad5: number
  readonly NumberPad6: number
  readonly NumberPad7: number
  readonly NumberPad8: number
  readonly NumberPad9: number
  readonly Multiply: number
  readonly Add: number
  readonly Separator: number
  readonly Subtract: number
  readonly Decimal: number
  readonly Divide: number
  readonly F1: number
  readonly F2: number
  readonly F3: number
  readonly F4: number
  readonly F5: number
  readonly F6: number
  readonly F7: number
  readonly F8: number
  readonly F9: number
  readonly F10: number
  readonly F11: number
  readonly F12: number
  readonly F13: number
  readonly F14: number
  readonly F15: number
  readonly F16: number
  readonly F17: number
  readonly F18: number
  readonly F19: number
  readonly F20: number
  readonly F21: number
  readonly F22: number
  readonly F23: number
  readonly F24: number
  readonly NavigationView: number
  readonly NavigationMenu: number
  readonly NavigationUp: number
  readonly NavigationDown: number
  readonly NavigationLeft: number
  readonly NavigationRight: number
  readonly NavigationAccept: number
  readonly NavigationCancel: number
  readonly NumberKeyLock: number
  readonly Scroll: number
  readonly LeftShift: number
  readonly RightShift: number
  readonly LeftControl: number
  readonly RightControl: number
  readonly LeftMenu: number
  readonly RightMenu: number
  readonly GoBack: number
  readonly GoForward: number
  readonly Refresh: number
  readonly Stop: number
  readonly Search: number
  readonly Favorites: number
  readonly GoHome: number
  readonly GamepadA: number
  readonly GamepadB: number
  readonly GamepadX: number
  readonly GamepadY: number
  readonly GamepadRightShoulder: number
  readonly GamepadLeftShoulder: number
  readonly GamepadLeftTrigger: number
  readonly GamepadRightTrigger: number
  readonly GamepadDPadUp: number
  readonly GamepadDPadDown: number
  readonly GamepadDPadLeft: number
  readonly GamepadDPadRight: number
  readonly GamepadMenu: number
  readonly GamepadView: number
  readonly GamepadLeftThumbstickButton: number
  readonly GamepadRightThumbstickButton: number
  readonly GamepadLeftThumbstickUp: number
  readonly GamepadLeftThumbstickDown: number
  readonly GamepadLeftThumbstickRight: number
  readonly GamepadLeftThumbstickLeft: number
  readonly GamepadRightThumbstickUp: number
  readonly GamepadRightThumbstickDown: number
  readonly GamepadRightThumbstickRight: number
  readonly GamepadRightThumbstickLeft: number
}

export const FontStyle: {
  readonly Normal: number
  readonly Oblique: number
  readonly Italic: number
}

export const TextDecorations: {
  readonly None: number
  readonly Underline: number
  readonly Strikethrough: number
}
