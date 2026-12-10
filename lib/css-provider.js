const binding = require('../binding')
const GObject = require('./object')
const wrap = require('./wrap')

module.exports = exports = class GTKCssProvider extends GObject {
  _init(opts) {
    return binding.cssProviderInit()
  }

  loadFromData(data) {
    binding.cssProviderLoadFromData(this._tag, data)

    return this
  }
}

wrap.register('GtkCssProvider', exports)
