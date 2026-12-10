const binding = require('../binding')
const GBoxed = require('./boxed')

module.exports = exports = class PangoFontDescription extends GBoxed {
  _init(opts) {
    return binding.fontDescriptionNew()
  }

  copy() {
    return new PangoFontDescription({ tag: binding.fontDescriptionCopy(this._tag) })
  }

  get family() {
    return binding.fontDescriptionFamily(this._tag)
  }

  set family(value) {
    binding.fontDescriptionFamily(this._tag, value)
  }

  setAbsoluteSize(size) {
    binding.fontDescriptionSetAbsoluteSize(this._tag, size)

    return this
  }
}
