# bare-win-ui

WinUI 3 for Bare on Windows. It gives you WinUI's elements in JavaScript, along with a runtime that starts the Windows App SDK for you, so a Bare app can have a native Windows window.

```
npm i bare-win-ui
```

## Usage

```js
const { Window, Canvas, TextBlock, SolidColorBrush } = require('bare-win-ui')

const window = new Window()

window.title = 'Hello'

const root = new Canvas()

root.background = new SolidColorBrush({ a: 255, r: 255, g: 255, b: 255 })

const text = new TextBlock()

text.text = 'Click me'
text.fontSize = 32

root.children.append(text)

let clicks = 0

root.on('pointerPressed', () => {
  text.text = `Clicked ${++clicks} times`
})

window.content = root
window.activate()
```

Build the app with `bare-build` and this runtime:

```console
bare-build --host win32-x64 --runtime bare-win-ui/runtime --identifier com.example.Hello index.js
```

Each class, method, property and event maps to one WinUI or WinRT API under the same name, with its first letter in lower case. Structs are plain objects with every field given, such as a colour as `{ a, r, g, b }` with components from 0 to 255. Enums are exported by the module under their own names, such as `Stretch.Uniform`, and async calls return promises. Lengths are in device independent pixels, except on `AppWindow` and `DisplayArea`, which use physical pixels. A listener gets the event args of its event, and WinUI is only asked to report an event while something listens to it. See [`docs/conventions.md`](docs/conventions.md) for the full set of rules.

## License

Apache-2.0
