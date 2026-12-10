const binding = require('../binding')
const GObject = require('./object')
const wrap = require('./wrap')
const PangoFontDescription = require('./font-description')

module.exports = exports = class PangoContext extends GObject {
  _init(opts) {
    return binding.contextInit()
  }

  get fontDescription() {
    return wrap(PangoFontDescription, binding.contextFontDescription(this._tag))
  }

  set fontDescription(value) {
    binding.contextFontDescription(this._tag, value._tag)
  }
}

wrap.register('PangoContext', exports)
