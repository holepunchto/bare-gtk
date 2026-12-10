const binding = require('../binding')
const GTKWidget = require('./widget')
const GDKSurface = require('./surface')
const wrap = require('./wrap')
const { answer: answers } = require('./events')

module.exports = exports = class GTKWindow extends GTKWidget {
  static _answers = {
    closeRequest: binding.WINDOW_EVENT_CLOSE_REQUEST
  }

  static _keptUntilDestroyed = true

  constructor(opts) {
    super(opts)

    binding.windowRetain(this._tag, this)
  }

  _init(opts) {
    return binding.windowInit()
  }

  getSurface() {
    return wrap(GDKSurface, binding.nativeGetSurface(this._tag))
  }

  getSurfaceTransform() {
    return binding.nativeGetSurfaceTransform(this._tag)
  }

  get focusWidget() {
    return wrap(GTKWidget, binding.rootFocus(this._tag))
  }

  set focusWidget(widget) {
    binding.rootFocus(this._tag, widget === null ? null : widget._tag)
  }

  get closeRequest() {
    return this._closeRequest ?? null
  }

  set closeRequest(answer) {
    if (answer !== null && typeof answer !== 'function') {
      throw new TypeError('Expected closeRequest to be a function or null')
    }

    answers(this, 'closeRequest', answer !== null)

    this._closeRequest = answer
  }

  close() {
    binding.windowClose(this._tag)
    return this
  }

  destroy() {
    binding.windowDestroy(this._tag)
    return this
  }

  present() {
    binding.windowPresent(this._tag)
    return this
  }

  get isActive() {
    return binding.windowIsActive(this._tag)
  }

  _closerequest() {
    return this._closeRequest()
  }

  get title() {
    return binding.windowTitle(this._tag)
  }

  set title(value) {
    binding.windowTitle(this._tag, value)
  }

  get defaultWidth() {
    return binding.windowDefaultWidth(this._tag)
  }

  set defaultWidth(value) {
    binding.windowDefaultWidth(this._tag, value)
  }

  get defaultHeight() {
    return binding.windowDefaultHeight(this._tag)
  }

  set defaultHeight(value) {
    binding.windowDefaultHeight(this._tag, value)
  }

  get child() {
    return wrap(GTKWidget, binding.windowChild(this._tag))
  }

  set child(widget) {
    binding.windowChild(this._tag, widget === null ? null : widget._tag)
  }
}

wrap.register('GtkWindow', exports)
