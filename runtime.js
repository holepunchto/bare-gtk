require.asset = require('require-asset')

const prebuilds = {}

exports.prebuilds = prebuilds

// What the app does under a test harness, which loads it before the tests.
exports.harness = {
  linux: require.resolve('./harness')
}

prebuilds['linux-x64'] = () => {
  return {
    type: 'executable',
    path: require.asset('./prebuilds/linux-x64/bare', __filename),
    dependencies: []
  }
}

prebuilds['linux-arm64'] = () => {
  return {
    type: 'executable',
    path: require.asset('./prebuilds/linux-arm64/bare', __filename),
    dependencies: []
  }
}
