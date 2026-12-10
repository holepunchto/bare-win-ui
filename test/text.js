const { test } = require('bare-tap')
const {
  FontFamily,
  FontStyle,
  Run,
  SolidColorBrush,
  TextAlignment,
  TextBlock,
  TextDecorations,
  TextTrimming,
  TextWrapping
} = require('..')
const { collect } = require('./helpers')

test('sets the text of a text block', (t) => {
  const block = new TextBlock()

  t.equal(block.text, '', 'empty')

  block.text = 'Grüße 👋'

  t.equal(block.text, 'Grüße 👋', 'round trips non-ASCII text')
})

test('sets how a text block lays out its text', (t) => {
  const block = new TextBlock()

  block.fontSize = 20
  block.lineHeight = 30
  block.maxLines = 2
  block.textAlignment = TextAlignment.Center
  block.textWrapping = TextWrapping.Wrap
  block.textTrimming = TextTrimming.CharacterEllipsis

  t.equal(block.fontSize, 20, 'font size')
  t.equal(block.lineHeight, 30, 'line height')
  t.equal(block.maxLines, 2, 'lines')
  t.equal(block.textAlignment, TextAlignment.Center, 'alignment')
  t.equal(block.textWrapping, TextWrapping.Wrap, 'wrapping')
  t.equal(block.textTrimming, TextTrimming.CharacterEllipsis, 'trimming')
})

test('wraps to the width it is given', (t) => {
  const block = new TextBlock()

  block.text = 'A string long enough to wrap onto more than one line when it is narrow'
  block.textWrapping = TextWrapping.Wrap

  block.measure(1000, Infinity)

  const wide = block.desiredSize.height

  block.measure(100, Infinity)

  t.ok(block.desiredSize.height > wide)
})

test('reads back a font family and brush whose wrappers are gone', async (t) => {
  const block = new TextBlock()

  const { family, brush } = style(block)

  await collect(family)
  await collect(brush)

  t.ok(block.fontFamily instanceof FontFamily, 'a font family')
  t.equal(block.fontFamily.source, 'Consolas', 'the family name')
  t.ok(block.foreground instanceof SolidColorBrush, 'a solid color brush')
  t.deepStrictEqual(block.foreground.color, { a: 255, r: 10, g: 20, b: 30 }, 'the colour')
})

function style(block) {
  const family = new FontFamily('Consolas')
  const brush = new SolidColorBrush({ a: 255, r: 10, g: 20, b: 30 })

  block.fontFamily = family
  block.foreground = brush

  return { family: new WeakRef(family), brush: new WeakRef(brush) }
}

test('shows runs of styled text', (t) => {
  const block = new TextBlock()
  const run = new Run()

  run.text = 'Bold'
  run.fontSize = 18
  run.fontWeight = { weight: 700 }
  run.fontStyle = FontStyle.Italic
  run.characterSpacing = 100
  run.textDecorations = TextDecorations.Underline

  t.equal(run.text, 'Bold', 'text')
  t.equal(run.fontSize, 18, 'font size')
  t.deepStrictEqual(run.fontWeight, { weight: 700 }, 'weight')
  t.equal(run.fontStyle, FontStyle.Italic, 'style')
  t.equal(run.characterSpacing, 100, 'spacing')
  t.equal(run.textDecorations, TextDecorations.Underline, 'decorations')

  block.inlines.append(run)

  t.equal(block.inlines.size, 1, 'one run')
  t.equal(block.text, 'Bold', 'the text of the runs')

  block.inlines.clear()

  t.equal(block.inlines.size, 0, 'cleared')
})

test('sets the colour of a brush', (t) => {
  const brush = new SolidColorBrush({ a: 255, r: 10, g: 20, b: 30 })

  t.deepStrictEqual(brush.color, { a: 255, r: 10, g: 20, b: 30 }, 'the colour')

  brush.color = { a: 128, r: 0, g: 0, b: 255 }

  t.deepStrictEqual(brush.color, { a: 128, r: 0, g: 0, b: 255 }, 'changed')

  t.throws(
    () => {
      brush.color = { a: 128, b: 255 }
    },
    TypeError,
    'every component is required'
  )
})
