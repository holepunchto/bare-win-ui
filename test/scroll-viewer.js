const { test } = require('bare-tap')
const {
  Canvas,
  HorizontalAlignment,
  ScrollBarVisibility,
  ScrollMode,
  ScrollViewer,
  VerticalAlignment
} = require('..')
const { mount, afterAnimationFrame } = require('./helpers')

function scrolling() {
  const viewer = new ScrollViewer()
  const content = new Canvas()

  content.width = 1000
  content.height = 2000
  content.horizontalAlignment = HorizontalAlignment.Left
  content.verticalAlignment = VerticalAlignment.Top

  viewer.horizontalScrollMode = ScrollMode.Enabled
  viewer.horizontalScrollBarVisibility = ScrollBarVisibility.Auto
  viewer.content = content

  return { viewer, content }
}

test('sets the content', (t) => {
  const { viewer, content } = scrolling()

  t.ok(viewer.content === content, 'same wrapper')

  viewer.content = null

  t.equal(viewer.content, null, 'removed')
})

test('sets the scroll modes', (t) => {
  const viewer = new ScrollViewer()

  viewer.verticalScrollMode = ScrollMode.Disabled
  viewer.verticalScrollBarVisibility = ScrollBarVisibility.Hidden

  t.equal(viewer.verticalScrollMode, ScrollMode.Disabled, 'mode')
  t.equal(viewer.verticalScrollBarVisibility, ScrollBarVisibility.Hidden, 'visibility')
})

test('measures what there is to scroll', async (t) => {
  const { viewer } = scrolling()

  await mount(t, viewer)

  t.equal(viewer.extentWidth, 1000, 'extent width')
  t.equal(viewer.extentHeight, 2000, 'extent height')
  t.equal(viewer.viewportWidth, viewer.actualWidth, 'viewport width')
  t.equal(viewer.viewportHeight, viewer.actualHeight, 'viewport height')
  t.equal(viewer.scrollableHeight, 2000 - viewer.viewportHeight, 'scrollable height')
})

test('scrolls on the next layout pass', async (t) => {
  const { viewer } = scrolling()

  await mount(t, viewer)

  const events = []

  viewer.on('viewChanged', (args) => events.push(args))

  t.equal(viewer.changeView(null, 100, null, true), true, 'accepted')
  t.equal(viewer.verticalOffset, 0, 'not yet')

  viewer.updateLayout()

  t.equal(viewer.verticalOffset, 100, 'scrolled')
  t.equal(viewer.horizontalOffset, 0, 'only along the axis asked for')

  await afterAnimationFrame()

  t.ok(events.length > 0, 'emitted')
  t.equal(events[events.length - 1].isIntermediate, false, 'and settled')
})

test('clamps an offset to what there is to scroll', async (t) => {
  const { viewer } = scrolling()

  await mount(t, viewer)

  viewer.changeView(1e6, 1e6, null, true)
  viewer.updateLayout()

  t.equal(viewer.horizontalOffset, viewer.scrollableWidth, 'horizontal')
  t.equal(viewer.verticalOffset, viewer.scrollableHeight, 'vertical')
})
