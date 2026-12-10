const binding = require('../binding')
const wrap = require('./wrap')
const GTKTextBuffer = require('./text-buffer')
const GTKWidget = require('./widget')

module.exports = exports = class GTKTextView extends GTKWidget {
  _init(opts) {
    return binding.textViewInit()
  }

  get buffer() {
    return wrap(GTKTextBuffer, binding.textViewBuffer(this._tag))
  }

  set buffer(buffer) {
    binding.textViewBuffer(this._tag, buffer === null ? null : buffer._tag)
  }

  get editable() {
    return binding.textViewEditable(this._tag)
  }

  set editable(value) {
    binding.textViewEditable(this._tag, value)
  }

  get wrapMode() {
    return binding.textViewWrapMode(this._tag)
  }

  set wrapMode(value) {
    binding.textViewWrapMode(this._tag, value)
  }

  get inputPurpose() {
    return binding.textViewInputPurpose(this._tag)
  }

  set inputPurpose(value) {
    binding.textViewInputPurpose(this._tag, value)
  }

  get inputHints() {
    return binding.textViewInputHints(this._tag)
  }

  set inputHints(value) {
    binding.textViewInputHints(this._tag, value)
  }

  get justification() {
    return binding.textViewJustification(this._tag)
  }

  set justification(value) {
    binding.textViewJustification(this._tag, value)
  }
}

wrap.register('GtkTextView', exports)
