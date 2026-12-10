const binding = require('../binding')
const GObject = require('./object')
const wrap = require('./wrap')

module.exports = exports = class GTKTextBuffer extends GObject {
  static _events = {
    changed: binding.TEXT_BUFFER_EVENT_CHANGED,
    'notify::cursorPosition': binding.TEXT_BUFFER_EVENT_NOTIFY_CURSOR_POSITION,
    insertText: binding.TEXT_BUFFER_EVENT_INSERT_TEXT,
    deleteRange: binding.TEXT_BUFFER_EVENT_DELETE_RANGE
  }

  // A wrapper of an existing buffer is made from its tag alone.
  constructor(table) {
    super(table === null || table === undefined ? { table } : table)
  }

  _init({ table }) {
    return binding.textBufferInit(table === null ? null : table._tag)
  }

  get text() {
    return binding.textBufferText(this._tag)
  }

  set text(value) {
    binding.textBufferText(this._tag, value)
  }

  get cursorPosition() {
    return binding.textBufferCursorPosition(this._tag)
  }

  getSelectionBounds() {
    return binding.textBufferGetSelectionBounds(this._tag)
  }

  selectRange(ins, bound) {
    binding.textBufferSelectRange(this._tag, ins, bound)

    return this
  }
}

wrap.register('GtkTextBuffer', exports)
