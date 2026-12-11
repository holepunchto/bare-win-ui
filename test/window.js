const { test } = require('bare-tap')
const {
  Application,
  Canvas,
  DispatcherShutdownMode,
  DisplayArea,
  DisplayAreaFallback,
  TextBox,
  Win32Interop,
  Window
} = require('..')
const { mount, afterAnimationFrame, requestClose } = require('./helpers')

test('sets the title', (t) => {
  const window = new Window()

  window.title = 'Hello'

  t.equal(window.title, 'Hello')
})

test('sets the content', (t) => {
  const window = new Window()
  const canvas = new Canvas()

  t.equal(window.content, null, 'no content')

  window.content = canvas

  t.ok(window.content === canvas, 'same wrapper')

  window.content = null

  t.equal(window.content, null, 'removed')
})

test('resizes the client area in physical pixels', async (t) => {
  const window = await mount(t, new Canvas())

  const { appWindow } = window
  const before = appWindow.clientSize

  const sizes = []

  window.on('sizeChanged', (args) => sizes.push(args.size))

  appWindow.resizeClient(500, 400)

  t.teardown(() => appWindow.resizeClient(before.width, before.height))

  t.deepStrictEqual(appWindow.clientSize, { width: 500, height: 400 }, 'client size')

  await afterAnimationFrame()

  const { width, height } = window.bounds

  t.deepStrictEqual(sizes[sizes.length - 1], { width, height }, 'emitted in DIPs')
})

test('is seen by the system in physical pixels', async (t) => {
  const window = await mount(t, new Canvas())

  const appWindow = window.appWindow
  const scale = window.content.xamlRoot.rasterizationScale

  t.ok(window.appWindow === appWindow, 'same wrapper')
  t.ok(appWindow.id !== 0n, 'an id')
  t.ok(appWindow.size.width >= window.bounds.width * scale, 'at least the client area')
})

test('has a native window', async (t) => {
  const window = await mount(t, new Canvas())

  const { id } = window.appWindow

  const hwnd = Win32Interop.getWindowFromWindowId(id)

  t.ok(hwnd !== 0n, 'a window handle')
  t.equal(Win32Interop.getWindowIdFromWindow(hwnd), id, 'the same window')
})

test('hosts its content in its window', async (t) => {
  const window = await mount(t, new Canvas())

  const environment = window.content.xamlRoot.contentIslandEnvironment

  t.ok(environment !== null, 'an environment')
  t.equal(environment.appWindowId, window.appWindow.id, 'the window')
})

test('is on a display', async (t) => {
  const window = await mount(t, new Canvas())

  const area = DisplayArea.getFromWindowId(window.appWindow.id, DisplayAreaFallback.Nearest)

  t.ok(area !== null, 'a display')
  t.ok(area.workArea.height <= area.outerBounds.height, 'the work area is within the bounds')
  t.ok(DisplayArea.primary.isPrimary, 'a primary display')
})

test('belongs to an application', (t) => {
  const application = Application.current

  t.ok(application !== null, 'started by the runtime')
  t.ok(Application.current === application, 'same wrapper')

  const { OnLastWindowClose } = DispatcherShutdownMode

  const mode = application.dispatcherShutdownMode

  t.teardown(() => {
    application.dispatcherShutdownMode = mode
  })

  application.dispatcherShutdownMode = OnLastWindowClose

  t.equal(application.dispatcherShutdownMode, OnLastWindowClose, 'shutdown mode')
})

test('hides and shows a second window', async (t) => {
  await mount(t, new Canvas())

  const window = new Window()

  t.teardown(() => window.close())

  window.activate()

  t.ok(window.appWindow.isVisible, 'shown')

  window.appWindow.hide()

  t.notOk(window.appWindow.isVisible, 'hidden')

  window.appWindow.show()

  t.ok(window.appWindow.isVisible, 'shown again')
})

test('rejects arguments of the wrong type', async (t) => {
  const window = await mount(t, new Canvas())

  const id = Number(window.appWindow.id)

  t.throws(() => Win32Interop.getWindowFromWindowId(id), TypeError, 'a number for an id')
  t.throws(() => Win32Interop.getWindowIdFromWindow(id), TypeError, 'a number for a handle')
  t.throws(
    () => DisplayArea.getFromWindowId(id, DisplayAreaFallback.Nearest),
    TypeError,
    'a number for a display id'
  )
  t.throws(() => window.appWindow.show(1), TypeError, 'a number for a boolean')
})

test('takes only null for nothing', (t) => {
  const window = new Window()
  const box = new TextBox()

  t.throws(
    () => {
      window.content = undefined
    },
    TypeError,
    'content'
  )

  t.throws(
    () => {
      box.background = undefined
    },
    TypeError,
    'a brush'
  )
})

test('closes a second window', async (t) => {
  await mount(t, new Canvas())

  const window = new Window()

  window.activate()
  window.close()

  t.pass('the app is still running')
})

test('a request to close is cancelled by a listener', async (t) => {
  await mount(t, new Canvas())

  const window = new Window()
  const { appWindow } = window

  let asked = false

  const onclosing = (args) => {
    asked = true

    args.cancel = true
  }

  appWindow.on('closing', onclosing)

  t.teardown(() => {
    appWindow.off('closing', onclosing)

    window.close()
  })

  window.activate()

  await requestClose(window)

  t.ok(asked, 'asked')
  t.ok(appWindow.isVisible, 'still open')
})

test('a request to close that is not cancelled closes the window', async (t) => {
  await mount(t, new Canvas())

  const window = new Window()
  const { appWindow } = window

  let asked = false
  let destroyed = false

  appWindow.once('closing', () => {
    asked = true
  })

  appWindow.once('destroying', () => {
    destroyed = true
  })

  t.teardown(() => {
    if (!destroyed) window.close()
  })

  window.activate()

  await requestClose(window)

  for (let frames = 0; !destroyed && frames < 60; frames++) {
    await afterAnimationFrame()
  }

  t.ok(asked, 'asked')
  t.ok(destroyed, 'closed')
})

test('a timer set from a XAML callback fires on time', async (t) => {
  // The frame resolves from a XAML callback, outside the loop of the runtime.
  await afterAnimationFrame()

  const start = Date.now()

  await new Promise((resolve) => setTimeout(resolve, 100))

  t.ok(Date.now() - start < 1000, `fired after ${Date.now() - start} ms`)
})
