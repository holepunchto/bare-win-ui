const { test } = require('bare-tap')
const {
  BitmapImage,
  Clipboard,
  DataPackage,
  DataPackageOperation,
  Image,
  StandardDataFormats,
  Stretch,
  UISettings
} = require('..')
const { mount } = require('./helpers')

test('round trips text through the clipboard', async (t) => {
  await mount(t, new Image())

  const data = new DataPackage()

  data.requestedOperation = DataPackageOperation.Copy
  data.setText('bare-win-ui')

  t.equal(data.requestedOperation, DataPackageOperation.Copy, 'an operation')

  Clipboard.setContent(data)

  const content = Clipboard.getContent()

  t.equal(content.contains(StandardDataFormats.text), true, 'holds text')
  t.equal(await content.getTextAsync(), 'bare-win-ui')
})

test('reports an image that cannot be read', async (t) => {
  const image = new Image()
  const source = new BitmapImage()

  source.uriSource = 'file:///C:/no/such/file.png'

  t.equal(source.uriSource.href, 'file:///C:/no/such/file.png', 'the address')

  image.stretch = Stretch.Uniform
  image.source = source

  t.equal(image.stretch, Stretch.Uniform, 'stretch')
  t.ok(image.source === source, 'same source wrapper')

  const failed = new Promise((resolve) => image.once('imageFailed', resolve))

  await mount(t, image)

  const args = await failed

  t.equal(typeof args.errorMessage, 'string', 'with a message')
})

test('a bitmap reports its own decode', async (t) => {
  const image = new Image()
  const source = new BitmapImage()

  const failed = new Promise((resolve) => source.once('imageFailed', resolve))

  image.source = source
  source.uriSource = 'file:///C:/no/such/file.png'

  await mount(t, image)

  const args = await failed

  t.equal(typeof args.errorMessage, 'string', 'with a message')
})

test('reads the text scale', (t) => {
  t.ok(new UISettings().textScaleFactor >= 1)
})
