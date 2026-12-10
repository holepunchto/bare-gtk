const binding = require('../binding')
const wrap = require('./wrap')
const GObject = require('./object')
const GDKContentFormats = require('./content-formats')

module.exports = exports = class GDKClipboard extends GObject {
  readTextAsync(cancellable) {
    return binding.clipboardReadTextAsync(this._tag, cancellable === null ? null : cancellable._tag)
  }

  setText(text) {
    binding.clipboardSetText(this._tag, text)

    return this
  }

  get formats() {
    return wrap(GDKContentFormats, binding.clipboardFormats(this._tag))
  }
}

wrap.register('GdkClipboard', exports)
