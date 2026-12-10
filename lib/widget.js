const binding = require('../binding')
const GObject = require('./object')
const wrap = require('./wrap')
const GDKCursor = require('./cursor')
const GDKFrameClock = require('./frame-clock')
const GTKLayoutManager = require('./layout-manager')
const PangoContext = require('./context')

module.exports = exports = class GTKWidget extends GObject {
  static _events = {
    hide: binding.WIDGET_EVENT_HIDE,
    'notify::scaleFactor': binding.WIDGET_EVENT_NOTIFY_SCALE_FACTOR,
    'notify::hasFocus': binding.WIDGET_EVENT_NOTIFY_HAS_FOCUS
  }

  get visible() {
    return binding.widgetVisible(this._tag)
  }

  set visible(value) {
    binding.widgetVisible(this._tag, value)
  }

  get opacity() {
    return binding.widgetOpacity(this._tag)
  }

  set opacity(value) {
    binding.widgetOpacity(this._tag, value)
  }

  get overflow() {
    return binding.widgetOverflow(this._tag)
  }

  set overflow(value) {
    binding.widgetOverflow(this._tag, value)
  }

  get widthRequest() {
    return binding.widgetWidthRequest(this._tag)
  }

  set widthRequest(value) {
    binding.widgetWidthRequest(this._tag, value)
  }

  get heightRequest() {
    return binding.widgetHeightRequest(this._tag)
  }

  set heightRequest(value) {
    binding.widgetHeightRequest(this._tag, value)
  }

  get scaleFactor() {
    return binding.widgetScaleFactor(this._tag)
  }

  getNative() {
    return wrap(GTKWidget, binding.widgetGetNative(this._tag))
  }

  get root() {
    // Required here, as a window is a widget.
    const GTKWindow = require('./window')

    return wrap(GTKWindow, binding.widgetRoot(this._tag))
  }

  get hasFocus() {
    return binding.widgetHasFocus(this._tag)
  }

  get parent() {
    return wrap(GTKWidget, binding.widgetParent(this._tag))
  }

  getFirstChild() {
    return wrap(GTKWidget, binding.widgetGetFirstChild(this._tag))
  }

  getLastChild() {
    return wrap(GTKWidget, binding.widgetGetLastChild(this._tag))
  }

  getNextSibling() {
    return wrap(GTKWidget, binding.widgetGetNextSibling(this._tag))
  }

  getPrevSibling() {
    return wrap(GTKWidget, binding.widgetGetPrevSibling(this._tag))
  }

  get layoutManager() {
    return wrap(GTKLayoutManager, binding.widgetLayoutManager(this._tag))
  }

  set layoutManager(manager) {
    binding.widgetLayoutManager(this._tag, manager === null ? null : manager._tag)
  }

  getWidth() {
    return binding.widgetGetWidth(this._tag)
  }

  getHeight() {
    return binding.widgetGetHeight(this._tag)
  }

  grabFocus() {
    return binding.widgetGrabFocus(this._tag)
  }

  addCssClass(name) {
    binding.widgetAddCssClass(this._tag, name)

    return this
  }

  removeCssClass(name) {
    binding.widgetRemoveCssClass(this._tag, name)

    return this
  }

  hasCssClass(name) {
    return binding.widgetHasCssClass(this._tag, name)
  }

  get canTarget() {
    return binding.widgetCanTarget(this._tag)
  }

  set canTarget(value) {
    binding.widgetCanTarget(this._tag, value)
  }

  get cursor() {
    return wrap(GDKCursor, binding.widgetCursor(this._tag))
  }

  set cursor(value) {
    binding.widgetCursor(this._tag, value === null ? null : value._tag)
  }

  getFrameClock() {
    return wrap(GDKFrameClock, binding.widgetGetFrameClock(this._tag))
  }

  getPangoContext() {
    return wrap(PangoContext, binding.widgetGetPangoContext(this._tag))
  }

  setCursorFromName(name) {
    binding.widgetSetCursorFromName(this._tag, name)

    return this
  }

  get sensitive() {
    return binding.widgetSensitive(this._tag)
  }

  set sensitive(value) {
    binding.widgetSensitive(this._tag, value)
  }

  measure(orientation, forSize) {
    return binding.widgetMeasure(this._tag, orientation, forSize)
  }

  computeBounds(target) {
    return binding.widgetComputeBounds(this._tag, target._tag)
  }

  computePoint(target, x, y) {
    return binding.widgetComputePoint(this._tag, target._tag, x, y)
  }

  insertAfter(parent, previousSibling) {
    binding.widgetInsertAfter(
      this._tag,
      parent._tag,
      previousSibling === null ? null : previousSibling._tag
    )

    return this
  }

  insertBefore(parent, nextSibling) {
    binding.widgetInsertBefore(
      this._tag,
      parent._tag,
      nextSibling === null ? null : nextSibling._tag
    )

    return this
  }

  addController(controller) {
    binding.widgetAddController(this._tag, controller._tag)

    return this
  }

  removeController(controller) {
    binding.widgetRemoveController(this._tag, controller._tag)

    return this
  }

  unparent() {
    binding.widgetUnparent(this._tag)

    return this
  }
}

wrap.register('GtkWidget', exports)
