const { test } = require('bare-tap')
const { Canvas, WebView2 } = require('..')
const { mount, collect } = require('./helpers')

test('starts a web view whose wrapper is gone', async (t) => {
  const canvas = new Canvas()

  await mount(t, canvas)

  await collect(append(canvas))

  const view = canvas.children.getAt(0)

  t.ok(view instanceof WebView2, 'a web view')

  await view.ready()

  t.ok(view.settings !== null, 'started')
})

function append(canvas) {
  const view = new WebView2()

  canvas.children.append(view)

  return new WeakRef(view)
}
