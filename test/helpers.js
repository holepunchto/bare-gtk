const { Display } = require('bare-x11')
const xtest = require('bare-x11-xtest')
const { Window } = require('..')

// A window cannot be closed, so the tests share one and swap its child.
let window = null

function shared() {
  if (window === null) {
    window = new Window()
    window.defaultSize = [400, 300]
    window.visible = true
  }

  return window
}

exports.mount = async function mount(t, child) {
  const window = shared()

  window.child = child

  t.teardown(() => {
    window.child = null
  })

  // GTK only lays out and draws new content on its next frame.
  await exports.frame()

  return window
}

// Without a window manager, the active window is whichever was made last, and
// the tests make hidden ones that never draw, so frames are timed by the shared
// window.
exports.frame = function frame() {
  return afterAnimationFrame(shared())
}

exports.place = function place(parent, child, frame) {
  child.insertBefore(parent)

  parent.layoutManager.getLayoutChild(child).frame = frame
}

// GTK reports event coordinates as single precision floats.
exports.round = function round(value) {
  return Math.round(value * 1000) / 1000
}

// The frame after the next one only starts once the next one, which has every
// change made before the call, has been laid out and drawn.
function afterAnimationFrame(widget) {
  return new Promise((resolve) => {
    let frames = 2

    tick(widget, () => {
      if (--frames > 0) return false

      resolve()

      return true
    })
  })
}

// A frame clock is only reached weakly, so a handler of one that is still
// updating is kept here.
const updating = new Set()

// Calls `ontick` in the update phase of every frame of `widget`, which comes
// before it is laid out and drawn, until it returns true.
function tick(widget, ontick) {
  const clock = widget.frameClock

  if (clock === null) throw new Error('The widget has not been realized, so it has no frame clock')

  updating.add(onupdate)

  clock.on('update', onupdate).beginUpdating()

  return stop

  function onupdate() {
    if (ontick()) stop()
  }

  function stop() {
    if (updating.delete(onupdate)) clock.off('update', onupdate).endUpdating()
  }
}

// One simulated mouse, driven through the XTest extension. Points are in the
// coordinates of the widget they are given for, and default to its middle.
exports.Pointer = class Pointer {
  constructor() {
    this._display = Display.open()
    this._widget = null
  }

  async down(widget, x, y) {
    if (this._widget !== null) throw new Error('Pointer is already down')

    await this._reach(widget, x, y)

    this._move(widget, x, y)

    xtest.fakeButtonEvent(this._display, 1, true)

    this._display.sync()
    this._widget = widget

    await this._frame(widget)
  }

  async move(widget, x, y) {
    if (this._widget === null) throw new Error('Pointer is not down')

    this._move(widget, x, y)

    this._display.sync()

    await this._frame(widget)
  }

  async up() {
    if (this._widget === null) throw new Error('Pointer is not down')

    const widget = this._widget

    this._release()

    await this._frame(widget)
  }

  async tap(widget, x, y) {
    await this.down(widget, x, y)
    await this.up()
  }

  destroy() {
    if (this._widget !== null) this._release()

    this._display.close()
  }

  // Another window can be in front of the point, so the window of the widget
  // is raised first.
  async _reach(widget, x, y) {
    for (let frames = 0; this._covered(widget, x, y); frames++) {
      if (frames === 60) throw new Error('The widget is covered at the point')

      await this._frame(widget)
    }
  }

  // A widget stops getting frames once its window is hidden, so the run goes on
  // when it is.
  _frame(widget) {
    const window = widget.native

    if (window === null || !window.visible) return Promise.resolve()

    return new Promise((resolve) => {
      let frames = 2

      const stop = tick(widget, () => --frames === 0 && done())

      window.on('hide', done)

      function done() {
        stop()
        window.off('hide', done)
        resolve()

        return true
      }
    })
  }

  _release() {
    xtest.fakeButtonEvent(this._display, 1, false)

    this._display.sync()
    this._widget = null
  }

  _covered(widget, x, y) {
    const point = this._point(widget, x, y)
    const root = this._display.defaultRootWindow
    const window = this._toplevel(widget.native.surface.xid)

    const { child } = this._display.translateCoordinates(root, root, point.x, point.y)

    if (child === window) return false

    this._display.raiseWindow(window)
    this._display.sync()

    return true
  }

  // A window manager can put the window in a frame of its own, which is what is
  // stacked among the other windows.
  _toplevel(window) {
    const root = this._display.defaultRootWindow

    while (true) {
      const { parent } = this._display.queryTree(window)

      if (parent === root) return window

      window = parent
    }
  }

  _move(widget, x, y) {
    const point = this._point(widget, x, y)

    xtest.fakeMotionEvent(this._display, xtest.CURRENT_SCREEN, point.x, point.y)
  }

  _point(widget, x = widget.width / 2, y = widget.height / 2) {
    const native = widget.native
    const surface = native.surface
    const xid = surface === null ? null : surface.xid

    if (xid === null) throw new Error('Simulated input needs GDK to run on X11')

    const [left, top] = widget.computePoint(native, x, y)
    const [dx, dy] = native.surfaceTransform
    const scale = surface.scaleFactor

    return this._display.translateCoordinates(
      xid,
      this._display.defaultRootWindow,
      Math.round((left + dx) * scale),
      Math.round((top + dy) * scale)
    )
  }
}
