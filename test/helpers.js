const user32 = require('bare-user32')
const { CompositionTarget, Win32Interop, Window } = require('..')

const {
  GA_ROOT,
  SM_XVIRTUALSCREEN,
  SM_YVIRTUALSCREEN,
  SM_CXVIRTUALSCREEN,
  SM_CYVIRTUALSCREEN,
  INPUT_MOUSE,
  INPUT_KEYBOARD,
  KEYEVENTF_KEYUP,
  MOUSEEVENTF_MOVE,
  MOUSEEVENTF_LEFTDOWN,
  MOUSEEVENTF_LEFTUP,
  MOUSEEVENTF_ABSOLUTE,
  MOUSEEVENTF_VIRTUALDESK
} = user32.constants

const VK_MENU = 0x12
const VK_F4 = 0x73

let window = null
let sized = false

exports.mount = async function mount(t, content) {
  if (window === null) {
    window = new Window()
    window.activate()
  }

  window.content = content

  t.teardown(() => {
    window.content = null
  })

  // XAML only lays out and draws new content on its next frame.
  await exports.afterAnimationFrame()

  // The size of a window is in physical pixels, and the scale is only known
  // once there is content.
  if (!sized) {
    const scale = content.xamlRoot.rasterizationScale

    window.appWindow.resizeClient(Math.round(400 * scale), Math.round(300 * scale))

    sized = true

    await exports.afterAnimationFrame()
  }

  return window
}

// The frame after the next one only starts once the next one, which has every
// change made before the call, has been laid out and drawn. The rendering event
// is raised once per frame, before it is rendered.
exports.afterAnimationFrame = function afterAnimationFrame() {
  return new Promise((resolve) => {
    let frames = 2

    CompositionTarget.on('rendering', onrendering)

    function onrendering() {
      if (--frames > 0) return

      CompositionTarget.off('rendering', onrendering)

      resolve()
    }
  })
}

// Collects what is reported as an uncaught exception until the test ends.
exports.uncaught = function uncaught(t) {
  const errors = []

  const onuncaught = (err) => errors.push(err)

  Bare.on('uncaughtException', onuncaught)

  t.teardown(() => Bare.off('uncaughtException', onuncaught))

  return errors
}

// Nothing can ask for a garbage collection, so this allocates until the target
// of `ref` is collected, and throws if it is not. A target made before an
// object is no younger, so a collection that takes it takes that object too.
// The allocations live through a few collections, as only a full collection
// reaches objects that have.
exports.collect = async function collect(ref) {
  let garbage = []

  for (let rounds = 0; ref.deref() !== undefined; rounds++) {
    if (rounds === 500) throw new Error('The target was not collected')

    garbage.push(new Array(1e6).fill(0))

    if (garbage.length > 16) garbage = []

    await new Promise((resolve) => setTimeout(resolve, 0))
  }
}

// Alt+F4 asks the system to close the foreground window, as the close button
// does, so it is only sent once the window is in the foreground.
exports.requestClose = async function requestClose(window) {
  const hwnd = Win32Interop.getWindowFromWindowId(window.appWindow.id)

  for (let frames = 0; user32.getForegroundWindow() !== hwnd; frames++) {
    if (frames === 60) throw new Error('The window is not in the foreground')

    user32.setForegroundWindow(hwnd)

    await exports.afterAnimationFrame()
  }

  const sent = user32.sendInput([
    { type: INPUT_KEYBOARD, ki: { vk: VK_MENU } },
    { type: INPUT_KEYBOARD, ki: { vk: VK_F4 } },
    { type: INPUT_KEYBOARD, ki: { vk: VK_F4, flags: KEYEVENTF_KEYUP } },
    { type: INPUT_KEYBOARD, ki: { vk: VK_MENU, flags: KEYEVENTF_KEYUP } }
  ])

  if (sent !== 4) throw new Error('Input was blocked')

  await exports.afterAnimationFrame()
}

// One simulated mouse, driven through the input queue of the system. Points are
// in the coordinates of the element they are given for, and default to its
// middle.
exports.Pointer = class Pointer {
  constructor() {
    this._pressed = false
  }

  async down(element, x, y) {
    if (this._pressed) throw new Error('Pointer is already down')

    await reach(element, x, y)

    send({ flags: MOUSEEVENTF_LEFTDOWN })

    this._pressed = true

    await exports.afterAnimationFrame()
  }

  async move(element, x, y) {
    if (!this._pressed) throw new Error('Pointer is not down')

    moveTo(element, x, y)

    await exports.afterAnimationFrame()
  }

  async up() {
    if (!this._pressed) throw new Error('Pointer is not down')

    this._release()

    await exports.afterAnimationFrame()
  }

  async tap(element, x, y) {
    await this.down(element, x, y)
    await this.up()
  }

  destroy() {
    if (this._pressed) this._release()
  }

  _release() {
    send({ flags: MOUSEEVENTF_LEFTUP })

    this._pressed = false
  }
}

// Another window can be in front of the point, so the window of the element is
// brought to the foreground first, and the pointer is then moved over the
// element so that it sees the pointer enter before the press.
async function reach(element, x, y) {
  for (let frames = 0; covered(element, x, y); frames++) {
    if (frames === 60) throw new Error('The element is covered at the point')

    await exports.afterAnimationFrame()
  }

  moveTo(element, x, y)

  await exports.afterAnimationFrame()
}

function covered(element, x, y) {
  const { window, screen } = locate(element, x, y)
  const top = user32.windowFromPoint(screen.x, screen.y)

  if (top !== null && user32.getAncestor(top, GA_ROOT) === window) return false

  user32.setForegroundWindow(window)

  return true
}

function moveTo(element, x, y) {
  send({
    ...normalize(locate(element, x, y).screen),
    flags: MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_VIRTUALDESK
  })
}

function send(mi) {
  const sent = user32.sendInput([{ type: INPUT_MOUSE, mi }])

  if (sent === 0) throw new Error('Input was blocked')
}

function locate(element, x = element.actualWidth / 2, y = element.actualHeight / 2) {
  const root = element.xamlRoot
  const scale = root.rasterizationScale
  const point = element.transformToVisual(null).transformPoint(x, y)
  const window = Win32Interop.getWindowFromWindowId(root.contentIslandEnvironment.appWindowId)

  const screen = user32.clientToScreen(
    window,
    Math.round(point.x * scale),
    Math.round(point.y * scale)
  )

  return { window, screen }
}

// Absolute input is given in units of 1/65536 of the virtual screen.
function normalize(screen) {
  const left = user32.getSystemMetrics(SM_XVIRTUALSCREEN)
  const top = user32.getSystemMetrics(SM_YVIRTUALSCREEN)
  const width = user32.getSystemMetrics(SM_CXVIRTUALSCREEN)
  const height = user32.getSystemMetrics(SM_CYVIRTUALSCREEN)

  return {
    dx: Math.round(((screen.x - left + 0.5) * 65536) / width),
    dy: Math.round(((screen.y - top + 0.5) * 65536) / height)
  }
}
