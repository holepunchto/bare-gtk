const binding = require('../binding')
const GTKDialog = require('./dialog')
const GTKWindow = require('./window')
const wrap = require('./wrap')

module.exports = exports = class GTKMessageDialog extends GTKDialog {
  // A wrapper of an existing dialog is made from its tag alone.
  constructor(parent, flags, type, buttons, message) {
    super(
      parent === null || parent instanceof GTKWindow
        ? { parent, flags, type, buttons, message }
        : parent
    )
  }

  _init({ parent, flags, type, buttons, message }) {
    return binding.messageDialogNew(
      parent === null ? null : parent._tag,
      flags,
      type,
      buttons,
      message
    )
  }

  get text() {
    return binding.messageDialogText(this._tag)
  }

  set text(text) {
    binding.messageDialogText(this._tag, text)
  }

  get secondaryText() {
    return binding.messageDialogSecondaryText(this._tag)
  }

  set secondaryText(text) {
    binding.messageDialogSecondaryText(this._tag, text)
  }
}

wrap.register('GtkMessageDialog', exports)
