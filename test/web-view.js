const { test } = require('bare-tap')
const { Canvas, CoreWebView2, CoreWebView2Settings, WebView2 } = require('..')
const { mount, collect } = require('./helpers')

test('starts a web view', async (t) => {
  const view = new WebView2()

  await mount(t, view)

  t.equal(view.coreWebView2, null, 'not started by its constructor')

  await view.ensureCoreWebView2Async()

  const core = view.coreWebView2

  t.ok(core instanceof CoreWebView2, 'started')
  t.ok(core.settings instanceof CoreWebView2Settings, 'has settings')
  t.equal(core.navigateToString('<p>Hello</p>'), core, 'navigates to a string')
  t.throws(() => core.navigate('https://attacker.example\0.trusted.example'), TypeError)
})

test('a web view whose wrapper is gone stays started', async (t) => {
  const canvas = new Canvas()

  await mount(t, canvas)

  await collect(await append(canvas))

  const view = canvas.children.getAt(0)

  t.ok(view instanceof WebView2, 'a web view')
  t.ok(view.coreWebView2 instanceof CoreWebView2, 'started')
})

test('a core web view cannot be constructed', (t) => {
  t.throws(() => new CoreWebView2(), TypeError)
})

async function append(canvas) {
  const view = new WebView2()

  canvas.children.append(view)

  await view.ensureCoreWebView2Async()

  return new WeakRef(view)
}
