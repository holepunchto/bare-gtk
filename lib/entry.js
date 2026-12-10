const binding = require('../binding')
const GTKWidget = require('./widget')
const wrap = require('./wrap')

module.exports = exports = class GTKEntry extends GTKWidget {
  static _events = {
    ...GTKWidget._events,
    changed: binding.EDITABLE_EVENT_CHANGED,
    'notify::cursorPosition': binding.EDITABLE_EVENT_NOTIFY_CURSOR_POSITION,
    insertText: binding.EDITABLE_EVENT_INSERT_TEXT,
    deleteText: binding.EDITABLE_EVENT_DELETE_TEXT,
    activate: binding.ENTRY_EVENT_ACTIVATE
  }

  _init(opts) {
    return binding.entryInit()
  }

  get text() {
    return binding.editableText(this._tag)
  }

  set text(value) {
    binding.editableText(this._tag, value)
  }

  get editable() {
    return binding.editableEditable(this._tag)
  }

  set editable(value) {
    binding.editableEditable(this._tag, value)
  }

  get cursorPosition() {
    return binding.editablePosition(this._tag)
  }

  setPosition(position) {
    binding.editablePosition(this._tag, position)

    return this
  }

  getSelectionBounds() {
    return binding.editableGetSelectionBounds(this._tag)
  }

  selectRegion(start, end) {
    binding.editableSelectRegion(this._tag, start, end)

    return this
  }

  grabFocusWithoutSelecting() {
    return binding.entryGrabFocusWithoutSelecting(this._tag)
  }

  get placeholderText() {
    return binding.entryPlaceholderText(this._tag)
  }

  set placeholderText(value) {
    binding.entryPlaceholderText(this._tag, value)
  }

  get visibility() {
    return binding.entryVisibility(this._tag)
  }

  set visibility(value) {
    binding.entryVisibility(this._tag, value)
  }

  get inputPurpose() {
    return binding.entryInputPurpose(this._tag)
  }

  set inputPurpose(value) {
    binding.entryInputPurpose(this._tag, value)
  }

  get inputHints() {
    return binding.entryInputHints(this._tag)
  }

  set inputHints(value) {
    binding.entryInputHints(this._tag, value)
  }

  get xalign() {
    return binding.editableXalign(this._tag)
  }

  set xalign(value) {
    binding.editableXalign(this._tag, value)
  }
}

wrap.register('GtkEntry', exports)
