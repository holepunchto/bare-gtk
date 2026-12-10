const binding = require('../binding')
const GTKWidget = require('./widget')
const wrap = require('./wrap')

module.exports = exports = class GTKLabel extends GTKWidget {
  // A wrapper of an existing label is made from its tag alone.
  constructor(str) {
    super(typeof str === 'object' && str !== null ? str : { str })
  }

  _init({ str }) {
    return binding.labelInit(str)
  }

  get label() {
    return binding.labelLabel(this._tag)
  }

  set label(value) {
    binding.labelLabel(this._tag, value)
  }

  setMarkup(markup) {
    binding.labelSetMarkup(this._tag, markup)

    return this
  }

  get wrap() {
    return binding.labelWrap(this._tag)
  }

  set wrap(value) {
    binding.labelWrap(this._tag, value)
  }

  get wrapMode() {
    return binding.labelWrapMode(this._tag)
  }

  set wrapMode(value) {
    binding.labelWrapMode(this._tag, value)
  }

  get xalign() {
    return binding.labelXalign(this._tag)
  }

  set xalign(value) {
    binding.labelXalign(this._tag, value)
  }

  get yalign() {
    return binding.labelYalign(this._tag)
  }

  set yalign(value) {
    binding.labelYalign(this._tag, value)
  }

  get justify() {
    return binding.labelJustify(this._tag)
  }

  set justify(value) {
    binding.labelJustify(this._tag, value)
  }

  get lines() {
    return binding.labelLines(this._tag)
  }

  set lines(value) {
    binding.labelLines(this._tag, value)
  }

  get ellipsize() {
    return binding.labelEllipsize(this._tag)
  }

  set ellipsize(value) {
    binding.labelEllipsize(this._tag, value)
  }
}

wrap.register('GtkLabel', exports)
