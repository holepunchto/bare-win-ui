const { test } = require('bare-tap')
const {
  Canvas,
  CanvasDevice,
  CanvasGeometry,
  CanvasPathBuilder,
  CanvasFigureLoop,
  CompositionPath,
  Compositor,
  ElementCompositionPreview,
  SolidColorBrush,
  SpriteVisual
} = require('..')
const { mount, collect } = require('./helpers')

test('reads back the child visual of an element', async (t) => {
  const canvas = new Canvas()

  await mount(t, canvas)

  await collect(attach(canvas))

  const visual = ElementCompositionPreview.getElementChildVisual(canvas)

  t.ok(visual instanceof SpriteVisual, 'a sprite visual')
  t.deepStrictEqual(visual.size, { x: 40, y: 30 }, 'its size')
})

function attach(canvas) {
  const { compositor } = ElementCompositionPreview.getElementVisual(canvas)

  const visual = compositor.createSpriteVisual()

  visual.size = { x: 40, y: 30 }

  ElementCompositionPreview.setElementChildVisual(canvas, visual)

  return new WeakRef(visual)
}

test('draws a Win2D path as a composition path', (t) => {
  const builder = new CanvasPathBuilder(CanvasDevice.getSharedDevice())

  builder.beginFigure(0, 0).addLine(10, 0).addLine(10, 10).endFigure(CanvasFigureLoop.Closed)

  const geometry = CanvasGeometry.createPath(builder)

  t.ok(geometry instanceof CanvasGeometry, 'a geometry')

  const { compositor } = ElementCompositionPreview.getElementVisual(new Canvas())

  const path = new CompositionPath(geometry)

  t.ok(compositor.createPathGeometry(path).path === path, 'drawn by a path geometry')
})

test('constructs a compositor and a Win2D device', (t) => {
  t.ok(new Compositor().createSpriteVisual() instanceof SpriteVisual, 'a compositor')

  const builder = new CanvasPathBuilder(new CanvasDevice(true))

  builder.beginFigure(0, 0).addLine(10, 10).endFigure(CanvasFigureLoop.Open)

  t.ok(CanvasGeometry.createPath(builder) instanceof CanvasGeometry, 'a software device')
})

test('rejects a colour component that is not finite', (t) => {
  const compositor = new Compositor()

  t.throws(() => compositor.createColorBrush({ a: NaN, r: 0, g: 0, b: 0 }), RangeError, 'NaN')
  t.throws(
    () => compositor.createColorBrush({ a: 255, r: Infinity, g: 0, b: 0 }),
    RangeError,
    'Infinity'
  )
  t.throws(() => new SolidColorBrush({ a: NaN, r: 0, g: 0, b: 0 }), RangeError, 'a struct')
})
