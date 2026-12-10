const binding = require('../binding')
const GObject = require('./object')
const wrap = require('./wrap')
const PangoContext = require('./context')
const PangoFontDescription = require('./font-description')

module.exports = exports = class PangoLayout extends GObject {
  // A wrapper of an existing layout is made from its tag alone.
  constructor(context) {
    super(context instanceof PangoContext ? { context } : context)
  }

  _init({ context }) {
    return binding.layoutNew(context._tag)
  }

  get text() {
    return binding.layoutText(this._tag)
  }

  set text(value) {
    binding.layoutText(this._tag, value)
  }

  setMarkup(markup) {
    binding.layoutSetMarkup(this._tag, markup)

    return this
  }

  get wrap() {
    return binding.layoutWrap(this._tag)
  }

  set wrap(value) {
    binding.layoutWrap(this._tag, value)
  }

  get width() {
    return binding.layoutWidth(this._tag)
  }

  set width(value) {
    binding.layoutWidth(this._tag, value)
  }

  get fontDescription() {
    return wrap(PangoFontDescription, binding.layoutFontDescription(this._tag))
  }

  set fontDescription(value) {
    binding.layoutFontDescription(this._tag, value === null ? null : value._tag)
  }

  getPixelSize() {
    return binding.layoutGetPixelSize(this._tag)
  }

  getLineCount() {
    return binding.layoutGetLineCount(this._tag)
  }
}

wrap.register('PangoLayout', exports)
