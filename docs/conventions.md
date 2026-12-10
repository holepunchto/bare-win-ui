# Conventions

Each API maps to one WinUI, WinRT, Win2D or WebView2 API, under the same name, and does not combine calls or invent names. This document describes how those APIs are translated to JavaScript, and lists the one part that diverges.

The WinRT metadata describes how WinRT maps to languages other than C++, and C# follows it. Where this document gives no rule of its own, such as for which arguments are nullable, the metadata decides.

## Classes

A class keeps its name without its namespace, so `Microsoft.UI.Xaml.Controls.TextBox` is `TextBox`. The declarations of a class name it with a `WinUI` prefix, such as `WinUITextBox` and `WinUIAppWindow`, whatever its namespace.

```js
const { Window, TextBox } = require('bare-win-ui')
```

A class whose members are all static, such as `FocusManager` or `Clipboard`, is a class with static members, as in WinRT.

An object lives as long as its wrapper, or as long as WinRT holds it, so nothing that counts references is exposed. An object has one wrapper, so reading the same object twice gives the same wrapper. It is wrapped as the most specific class that this module binds, going by its runtime class, as C# does, so a `ScrollViewer` read through a property typed `FrameworkElement` is a `ScrollViewer`. Handing an object to WinRT, such as setting `background` or adding a child, does not keep its wrapper. WinRT keeps the object, and reading it back after the wrapper is gone gives a new wrapper of the same class.

## Constructors

The constructor of a class takes the arguments of its WinRT constructor in the same order. Where WinRT has several constructors, the constructor takes the arguments of each, told apart by how many there are.

```js
const box = new TextBox()

new SolidColorBrush({ a: 255, r: 0, g: 120, b: 215 })
new FontFamily('Segoe UI')
```

A class that WinRT does not let you construct, or whose instance WinRT hands out, such as `DisplayArea`, throws a `TypeError` when constructed. Its instance comes from the method or property that gives it. The runtime makes the one application, so `Application` throws too, and the application comes from `Application.current`.

```js
const area = DisplayArea.primary
```

## Properties

A property keeps its name with its first letter in lower case, and is a JavaScript property: `IsHitTestVisible` is `isHitTestVisible`. A static property is a static property of the class.

```js
box.isEnabled = false
window.title = 'Hello'
```

A property that WinRT only reads is only read.

```js
appWindow.isVisible // `true` or `false`
```

A property that holds a struct takes and returns a plain object, as described under Values.

```js
control.padding = { left: 8, top: 4, right: 8, bottom: 4 }
```

## Methods

A method keeps its name with its first letter in lower case, and its arguments keep their order: `GetTemplateChild` is `getTemplateChild`. A static method is a static method of the class. A protected method, such as `GetTemplateChild`, is a method like any other.

```js
control.getTemplateChild('ContentPresenter')
```

An argument can be left out only where WinRT has an overload without it. `AppWindow` has `Show()` next to `Show(activateWindow)`, so both work, but `DisplayArea.GetFromWindowId` always takes the fallback.

```js
appWindow.show()
DisplayArea.getFromWindowId(appWindow.id, DisplayAreaFallback.Primary)
```

Where two overloads take the same number of arguments, the one that WinRT marks as the default keeps the name, and the other takes the name that its `Overload` attribute gives it.

A struct argument is flattened into its fields, unless that is ambiguous.

```js
// TransformPoint(Point)
transform.transformPoint(10, 10)

// Measure(Size)
element.measure(100, Infinity)
```

A method that returns nothing returns the object it was called on, so calls can be chained.

A method with out parameters returns an object keyed by their names, with what the method returns, if anything, as `result`. Where the return value only says whether the out parameters were filled, the object holds the out parameters alone, and the method returns `null` instead when they were not.

```js
// IndexOf(value, out index)
const found = panel.children.indexOf(box) // { index } or null
```

An argument of the wrong type throws a `TypeError` before WinRT is called. That includes an object of the wrong class, and `null` where WinRT does not take it. Only `null` stands for nothing, so `undefined` throws.

A call that fails throws an `Error` with WinRT's message and the `HRESULT` of the failure as `code`. The code is unsigned, as Windows writes it, so `E_INVALIDARG` is `0x80070057`.

## Async calls

A method that returns an `IAsyncAction` or an `IAsyncOperation` returns a promise instead. The promise resolves with the result of the operation, and rejects with its error.

```js
const result = await dialog.showAsync()
```

A method that returns an operation with progress takes a function as its last argument, or `null`, which gets each progress value. The promise is returned as it is, so `await` gives its result.

```js
await packageManager.addPackageByUriAsync(uri, options, (progress) => {
  console.log(progress.percentage)
})
```

## Events

An event keeps its name with its first letter in lower case: `PointerPressed` is `pointerPressed`. A listener gets the event args, and not the sender, as that is the object the listener is on. A change made to the event args, such as setting `handled`, reaches WinRT once the listeners return.

```js
element.on('pointerPressed', (args) => {
  const point = args.getCurrentPoint(element)

  args.handled = true
})
```

An event is an event of the class that declares it, so every subclass has it too.

WinRT is only asked to report an event while something listens to it. An object that is listened to keeps its wrapper, and so stays alive, until its last listener is removed, even once WinRT no longer holds it. So remove your listeners when you are done with an object.

A listener that throws is reported as an uncaught exception, which Bare's `uncaughtException` event can catch.

## Values

A string is a JavaScript string, and `null` is `null`, both ways. A number is a JavaScript number, except a 64-bit identifier, such as a `WindowId` or a window handle, which is a `BigInt`. A `Uri` is a JavaScript `URL`, and a method or property that takes one also takes a string.

```js
bitmap.uriSource = 'ms-appx:///Assets/icon.png'
```

A struct is a plain object with the names of its fields, with their first letter in lower case, and every field must be given, as WinRT has no partial struct. A field that its type cannot hold, such as a color component that is not a number from 0 to 255, throws a `RangeError`.

- A `Point` is `{ x, y }`, a `Size` is `{ width, height }` and a `Rect` is `{ x, y, width, height }`.
- A `Color` is `{ a, r, g, b }`.
- A `Thickness` is `{ left, top, right, bottom }`, and a `CornerRadius` is `{ topLeft, topRight, bottomRight, bottomLeft }`.
- A `Matrix4x4` is `{ m11, m12, ..., m44 }`.

A collection that WinRT hands out, such as the `UIElementCollection` of a panel, is a class with the methods of its interface, so a change to it reaches WinRT. A list passed to a method is an array.

```js
panel.children.append(box)
```

Sizes are in device-independent pixels, as in WinUI. `AppWindow` and `DisplayArea` use physical pixels, as they do in WinRT.

## Constants

An enum is exported by the module under its name, as WinRT puts an enum in a namespace and not in a class. A value keeps its name as C# sees it, and the values are read from WinRT. A set of flags combines with `|`.

```js
const { ContentDialogButton, Stretch } = require('bare-win-ui')

dialog.defaultButton = ContentDialogButton.Primary
image.stretch = Stretch.UniformToFill
```

## Divergences

`WebView2` and `CoreWebView2` are one class. A `WebView2` element only gets its `CoreWebView2` once it has started, and splitting them would hand JavaScript an object that is not there yet. So the members of `CoreWebView2` that this module binds, such as `settings`, `navigate()`, `navigateToString()` and `openDevToolsWindow()`, are members of `WebView2`. Its constructor starts it, as `EnsureCoreWebView2Async()` does, and `ready()` returns a promise that resolves once it has started. As a `CoreWebView2` only exists once the web view has started, `navigate()`, `navigateToString()` and `openDevToolsWindow()` wait for it and return a promise, where the methods of `CoreWebView2` return nothing. A web view that was read back rather than constructed starts when `ready()` is first called.

```js
const view = new WebView2()

await view.ready()

view.navigate('https://example.com')
```
