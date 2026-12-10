const { test } = require('bare-tap')
const { AddPackageOptions, BitmapImage, PackageManager, WebView2 } = require('..')

const uri = 'https://attacker.example\0.trusted.example'

test('rejects URIs with a NUL', async (t) => {
  const image = new BitmapImage()

  t.throws(() => {
    image.uriSource = uri
  }, TypeError)

  t.throws(
    () => new PackageManager().addPackageByUriAsync(uri, new AddPackageOptions(), null),
    TypeError
  )

  const view = new WebView2()

  t.throws(() => {
    view.source = uri
  }, TypeError)

  await t.rejects(() => view.navigate(uri), TypeError)
})

test('throws the HRESULT of a URI that does not parse', (t) => {
  const packageManager = new PackageManager()
  const options = new AddPackageOptions()

  let error = null

  try {
    packageManager.addPackageByUriAsync('not a uri', options, null)
  } catch (err) {
    error = err
  }

  t.ok(error instanceof Error, 'an error')
  t.equal(error && error.code, 0x80070057, 'E_INVALIDARG')

  t.throws(() => packageManager.addPackageByUriAsync(42, options, null), TypeError, 'a number')
  t.throws(
    () => packageManager.addPackageByUriAsync('file:///C:/a.msix', options, 42),
    TypeError,
    'a number for progress'
  )
})

test('constructs a bitmap image from a URI', (t) => {
  const image = new BitmapImage('file:///C:/image.png')

  t.equal(image.uriSource.href, 'file:///C:/image.png')
})
