const binding = require('../binding')
const wrap = require('./wrap')
const GTKWidget = require('./widget')
const GTKWindow = require('./window')

module.exports = exports = class GTKDialog extends GTKWindow {
  static _events = {
    ...GTKWindow._events,
    response: binding.DIALOG_EVENT_RESPONSE
  }

  _init(opts) {
    return binding.dialogInit()
  }

  addButton(buttonText, responseId) {
    return wrap(GTKWidget, binding.dialogAddButton(this._tag, buttonText, responseId))
  }

  response(responseId) {
    binding.dialogResponse(this._tag, responseId)

    return this
  }
}

wrap.register('GtkDialog', exports)
