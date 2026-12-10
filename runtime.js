require.asset = require('require-asset')

const prebuilds = {}

exports.prebuilds = prebuilds

// What the app does under a test harness, which loads it before the tests.
exports.harness = {
  win32: require.resolve('./harness')
}

prebuilds['win32-x64'] = () => {
  return {
    type: 'executable',
    path: require.asset('./prebuilds/win32-x64/bare.exe', __filename),
    dependencies: [
      require.asset('./prebuilds/win32-x64/bare/Microsoft.Graphics.Canvas.dll', __filename),
      require.asset('./prebuilds/win32-x64/bare/Microsoft.Web.WebView2.Core.dll', __filename),
      require.asset(
        './prebuilds/win32-x64/bare/Microsoft.WindowsAppRuntime.Bootstrap.dll',
        __filename
      ),
      require.asset('./prebuilds/win32-x64/bare/resources.pri', __filename)
    ]
  }
}

prebuilds['win32-arm64'] = () => {
  return {
    type: 'executable',
    path: require.asset('./prebuilds/win32-arm64/bare.exe', __filename),
    dependencies: [
      require.asset('./prebuilds/win32-arm64/bare/Microsoft.Graphics.Canvas.dll', __filename),
      require.asset('./prebuilds/win32-arm64/bare/Microsoft.Web.WebView2.Core.dll', __filename),
      require.asset(
        './prebuilds/win32-arm64/bare/Microsoft.WindowsAppRuntime.Bootstrap.dll',
        __filename
      ),
      require.asset('./prebuilds/win32-arm64/bare/resources.pri', __filename)
    ]
  }
}
