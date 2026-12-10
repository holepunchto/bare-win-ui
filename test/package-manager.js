const { test } = require('bare-tap')
const { AddPackageOptions, PackageManager } = require('..')

test('rejects adding a package that does not exist', async (t) => {
  const packageManager = new PackageManager()

  let error = null

  try {
    await packageManager.addPackageByUriAsync(
      'file:///C:/missing.msix',
      new AddPackageOptions(),
      null
    )
  } catch (err) {
    error = err
  }

  t.ok(error instanceof Error, 'an error')
  t.equal(typeof (error && error.code), 'number', 'with a code')
})
