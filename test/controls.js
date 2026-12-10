const { test } = require('bare-tap')
const {
  Canvas,
  ContentDialog,
  ContentDialogResult,
  FindNextElementOptions,
  FocusManager,
  FocusNavigationDirection,
  FocusState,
  FontFamily,
  InputScope,
  InputScopeName,
  InputScopeNameValue,
  Panel,
  PasswordBox,
  PasswordRevealMode,
  ProgressRing,
  ResourceDictionary,
  ScrollViewer,
  SolidColorBrush,
  TextAlignment,
  TextBox,
  TextWrapping,
  ToggleSwitch
} = require('..')
const { mount, Pointer, afterAnimationFrame, collect, uncaught } = require('./helpers')

test('sets the text of a text box', (t) => {
  const box = new TextBox()

  t.equal(box.text, '', 'empty')

  box.text = 'Grüße 👋'

  t.equal(box.text, 'Grüße 👋', 'round trips non-ASCII text')
})

test('emits when the text of a text box changes', async (t) => {
  const box = new TextBox()

  await mount(t, box)

  let changes = 0

  box.on('textChanged', () => changes++)
  box.text = 'Hello'

  await afterAnimationFrame()

  t.equal(changes, 1)
})

test('selects text in a text box', (t) => {
  const box = new TextBox()

  box.text = 'Hello'
  box.selectionStart = 1
  box.selectionLength = 2

  t.equal(box.selectionStart, 1, 'start')
  t.equal(box.selectionLength, 2, 'length')
})

test('sets the hints of a text box', (t) => {
  const box = new TextBox()

  t.equal(box.isReadOnly, false, 'writable')
  t.equal(box.acceptsReturn, false, 'one line')
  t.equal(box.placeholderText, '', 'no placeholder')

  box.isReadOnly = true
  box.acceptsReturn = true
  box.isSpellCheckEnabled = false
  box.placeholderText = 'Email'
  box.textWrapping = TextWrapping.Wrap
  box.textAlignment = TextAlignment.Right

  t.equal(box.isReadOnly, true, 'read only')
  t.equal(box.acceptsReturn, true, 'several lines')
  t.equal(box.isSpellCheckEnabled, false, 'no spell checking')
  t.equal(box.placeholderText, 'Email', 'placeholder')
  t.equal(box.textWrapping, TextWrapping.Wrap, 'wrapping')
  t.equal(box.textAlignment, TextAlignment.Right, 'alignment')
})

test('sets the input scope of a text box', (t) => {
  const box = new TextBox()
  const scope = new InputScope()

  scope.names.append(new InputScopeName(InputScopeNameValue.EmailSmtpAddress))

  box.inputScope = scope

  t.ok(box.inputScope === scope, 'same wrapper')
  t.equal(scope.names.size, 1, 'one name')
  t.equal(scope.names.getAt(0).nameValue, InputScopeNameValue.EmailSmtpAddress, 'the name')
  t.ok(scope.names.indexOf(scope.names.getAt(0)) !== null, 'found')
})

test('sets the thickness and radius of a control', (t) => {
  const box = new TextBox()

  const thickness = { left: 1, top: 2, right: 3, bottom: 4 }
  const radius = { topLeft: 1, topRight: 2, bottomRight: 3, bottomLeft: 4 }

  box.padding = thickness
  box.borderThickness = thickness
  box.cornerRadius = radius

  t.deepStrictEqual(box.padding, thickness, 'padding')
  t.deepStrictEqual(box.borderThickness, thickness, 'border')
  t.deepStrictEqual(box.cornerRadius, radius, 'corners')

  t.throws(
    () => {
      box.padding = { left: 1, top: 2, right: 3 }
    },
    TypeError,
    'every field is required'
  )
})

test('keeps resources by key', (t) => {
  const box = new TextBox()
  const resources = new ResourceDictionary()
  const brush = new SolidColorBrush({ a: 255, r: 255, g: 0, b: 0 })

  resources.insert('Brush', brush)
  resources.insert('Size', 12)

  box.resources = resources

  t.ok(box.resources === resources, 'same wrapper')
  t.equal(resources.size, 2, 'two entries')
  t.ok(resources.hasKey('Brush'), 'has a key')
  t.equal(resources.lookup('Size'), 12, 'a number')
  t.ok(resources.lookup('Brush') === brush, 'same object')

  resources.remove('Size')

  t.notOk(resources.hasKey('Size'), 'removed')
})

test('reads back a resource whose wrapper is gone', async (t) => {
  const resources = new ResourceDictionary()

  await collect(keep(resources))

  const family = resources.lookup('Family')

  t.ok(family instanceof FontFamily, 'a font family')
  t.equal(family.source, 'Consolas', 'its source')
})

function keep(resources) {
  const family = new FontFamily('Consolas')

  resources.insert('Family', family)

  return new WeakRef(family)
}

test('resolves a dialog that is hidden', async (t) => {
  const canvas = new Canvas()

  await mount(t, canvas)

  const dialog = new ContentDialog()

  dialog.xamlRoot = canvas.xamlRoot
  dialog.closeButtonText = 'Close'

  const result = dialog.showAsync()

  await afterAnimationFrame()

  dialog.hide()

  t.equal(await result, ContentDialogResult.None)
})

test('reports focus moving between text boxes', async (t) => {
  const canvas = new Canvas()
  const a = new TextBox()
  const b = new TextBox()

  Canvas.setTop(b, 50)

  canvas.children.append(a)
  canvas.children.append(b)

  await mount(t, canvas)

  const events = []

  a.on('gotFocus', () => events.push('gotFocus'))
  a.on('lostFocus', () => events.push('lostFocus'))

  t.equal(a.focus(FocusState.Programmatic), true, 'took the focus')

  await afterAnimationFrame()

  const options = new FindNextElementOptions()

  options.searchRoot = a.xamlRoot.content

  t.equal(FocusManager.tryMoveFocus(FocusNavigationDirection.Next, options), true, 'moved')

  await afterAnimationFrame()

  t.deepStrictEqual(events, ['gotFocus', 'lostFocus'])
})

test('focuses a text box with the pointer', async (t) => {
  const canvas = new Canvas()
  const box = new TextBox()

  box.width = 200

  Canvas.setLeft(box, 40)
  Canvas.setTop(box, 30)

  canvas.children.append(box)

  await mount(t, canvas)

  const pointer = new Pointer()

  t.teardown(() => pointer.destroy())

  const events = []

  box.on('gotFocus', () => events.push('gotFocus'))

  await pointer.tap(box)

  t.deepStrictEqual(events, ['gotFocus'])
})

test('sets the password of a password box', (t) => {
  const box = new PasswordBox()

  box.password = 'secret'
  box.placeholderText = 'Password'
  box.passwordRevealMode = PasswordRevealMode.Hidden

  t.equal(box.password, 'secret', 'password')
  t.equal(box.placeholderText, 'Password', 'placeholder')
  t.equal(box.passwordRevealMode, PasswordRevealMode.Hidden, 'reveal mode')
})

test('labels a toggle switch', (t) => {
  const toggle = new ToggleSwitch()

  toggle.onContent = 'Yes'
  toggle.offContent = ''

  t.equal(toggle.onContent, 'Yes', 'on')
  t.equal(toggle.offContent, '', 'off')
})

test('emits when a toggle switch is toggled', async (t) => {
  const toggle = new ToggleSwitch()

  await mount(t, toggle)

  let changes = 0

  toggle.on('toggled', () => changes++)

  t.equal(toggle.isOn, false, 'off')

  toggle.isOn = true

  await afterAnimationFrame()

  t.equal(toggle.isOn, true, 'on')
  t.equal(changes, 1, 'emitted for a change from code')
})

test('reports a listener that throws as an uncaught exception', async (t) => {
  const toggle = new ToggleSwitch()

  await mount(t, toggle)

  const errors = uncaught(t)
  const error = new Error('Listener failed')

  toggle.once('toggled', () => {
    throw error
  })

  toggle.isOn = true

  await afterAnimationFrame()

  t.deepStrictEqual(errors, [error], 'reported, and not thrown by the setter')

  let changes = 0

  toggle.on('toggled', () => changes++)
  toggle.isOn = false

  await afterAnimationFrame()

  t.equal(changes, 1, 'still emitted afterwards')
})

test('emits again once every listener was removed', async (t) => {
  const toggle = new ToggleSwitch()

  await mount(t, toggle)

  toggle.on('toggled', () => {}).removeAllListeners()

  let changes = 0

  toggle.on('toggled', () => changes++)
  toggle.isOn = true

  await afterAnimationFrame()

  t.equal(changes, 1)
})

test('keeps emitting while something listens', async (t) => {
  const ref = new WeakRef({})
  const toggle = new ToggleSwitch()

  const window = await mount(t, toggle)

  let changes = 0

  const onchanged = () => changes++

  toggle.xamlRoot.on('changed', onchanged)

  await collect(ref)

  t.teardown(() => toggle.xamlRoot.off('changed', onchanged))

  const { width, height } = window.appWindow.clientSize

  window.appWindow.resizeClient(width + 100, height + 100)

  t.teardown(() => window.appWindow.resizeClient(width, height))

  await afterAnimationFrame()

  t.ok(changes > 0)
})

test('lets go of a wrapper once nothing listens', async (t) => {
  const toggle = new ToggleSwitch()

  await mount(t, toggle)

  await collect(listenedTo(toggle.xamlRoot))

  t.pass('collected')
})

function listenedTo(root) {
  const onchanged = () => {}

  root.on('changed', onchanged).off('changed', onchanged)

  return new WeakRef(root)
}

test('wraps an object as its most specific class', async (t) => {
  const box = new TextBox()

  await mount(t, box)

  const part = box.getTemplateChild('ContentElement')

  t.ok(part instanceof ScrollViewer, 'a part read as a framework element')
  t.ok(part.parent instanceof Panel, 'a class that is not bound as its nearest bound base')
  t.ok(box.getTemplateChild('ContentElement') === part, 'the same wrapper')
})

test('toggles a toggle switch with the pointer', async (t) => {
  const canvas = new Canvas()
  const toggle = new ToggleSwitch()

  Canvas.setLeft(toggle, 40)
  Canvas.setTop(toggle, 30)

  canvas.children.append(toggle)

  await mount(t, canvas)

  const pointer = new Pointer()

  t.teardown(() => pointer.destroy())

  let changes = 0

  toggle.on('toggled', () => changes++)

  // Only the switch at the left takes a tap, and the label beside it does not.
  await pointer.tap(toggle, 20, toggle.actualHeight / 2)

  t.equal(changes, 1, 'changed')
  t.equal(toggle.isOn, true, 'on')
})

test('disables a control', (t) => {
  const toggle = new ToggleSwitch()

  t.equal(toggle.isEnabled, true, 'enabled')

  toggle.isEnabled = false

  t.equal(toggle.isEnabled, false, 'disabled')
})

test('does not toggle a disabled toggle switch with the pointer', async (t) => {
  const canvas = new Canvas()
  const toggle = new ToggleSwitch()

  toggle.isEnabled = false

  Canvas.setLeft(toggle, 40)
  Canvas.setTop(toggle, 30)

  canvas.children.append(toggle)

  await mount(t, canvas)

  const pointer = new Pointer()

  t.teardown(() => pointer.destroy())

  let changes = 0

  toggle.on('toggled', () => changes++)

  // Only the switch at the left takes a tap, and the label beside it does not.
  await pointer.tap(toggle, 20, toggle.actualHeight / 2)

  t.equal(changes, 0, 'not changed')
  t.equal(toggle.isOn, false, 'off')
})

test('finds a part of the control template once loaded', async (t) => {
  const toggle = new ToggleSwitch()

  await mount(t, toggle)

  t.ok(toggle.getTemplateChild('SwitchKnob') !== null, 'a part')
  t.equal(toggle.getTemplateChild('NoSuchPart'), null, 'no part')
})

test('sets the brushes of a control', (t) => {
  const box = new TextBox()
  const brush = new SolidColorBrush({ a: 255, r: 255, g: 0, b: 0 })

  box.background = brush
  box.foreground = brush
  box.borderBrush = brush

  t.ok(box.background === brush, 'same background wrapper')
  t.ok(box.foreground === brush, 'same foreground wrapper')
  t.ok(box.borderBrush === brush, 'same border wrapper')

  box.background = null

  t.equal(box.background, null, 'cleared')
})

test('reads back a brush whose wrapper is gone', async (t) => {
  const box = new TextBox()

  await collect(paint(box))

  t.ok(box.background instanceof SolidColorBrush, 'a solid color brush')
  t.deepStrictEqual(box.background.color, { a: 255, r: 255, g: 0, b: 0 }, 'the colour')
})

function paint(box) {
  const brush = new SolidColorBrush({ a: 255, r: 255, g: 0, b: 0 })

  box.background = brush

  return new WeakRef(brush)
}

test('sets the placeholder brush of a text box', (t) => {
  const brush = new SolidColorBrush({ a: 255, r: 255, g: 0, b: 0 })

  const box = new TextBox()

  box.placeholderForeground = brush

  t.ok(box.placeholderForeground === brush, 'same wrapper')

  box.placeholderForeground = null

  t.equal(box.placeholderForeground, null, 'cleared')
})

test('spins a progress ring', (t) => {
  const ring = new ProgressRing()

  t.equal(ring.isActive, true, 'active')

  ring.isActive = false

  t.equal(ring.isActive, false, 'inactive')
})
