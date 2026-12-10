const binding = require('../binding')
const GTKWidget = require('./widget')
const wrap = require('./wrap')

module.exports = exports = class GTKFixed extends GTKWidget {
  _init(opts) {
    return binding.fixedInit()
  }
}

wrap.register('GtkFixed', exports)
