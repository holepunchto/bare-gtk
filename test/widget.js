const { test } = require('bare-tap')
const {
  Display,
  Fixed,
  FrameLayout,
  GestureClick,
  Label,
  Orientation,
  Overflow,
  ScrolledWindow,
  TextBuffer,
  TextView,
  Viewport,
  Widget,
  Window
} = require('..')
const { collect, frame, mount } = require('./helpers')

test('builds a hierarchy', (t) => {
  const parent = new Fixed()
  const a = new Label(null)
  const b = new Label(null)
  const c = new Label(null)

  t.equal(a.parent, null, 'no parent')
  t.equal(parent.getFirstChild(), null, 'no children')

  a.insertBefore(parent, null)
  c.insertBefore(parent, null)
  b.insertAfter(parent, a)

  t.ok(a.parent === parent, 'same parent wrapper')
  t.ok(parent.getFirstChild() === a, 'first child')
  t.ok(parent.getLastChild() === c, 'last child')
  t.ok(a.getNextSibling() === b, 'inserted after')
  t.ok(c.getPrevSibling() === b, 'and before')

  b.unparent()

  t.equal(b.parent, null, 'removed')
  t.ok(a.getNextSibling() === c, 'siblings closed up')
})

test('inserts first and last', (t) => {
  const parent = new Fixed()
  const a = new Label(null)
  const b = new Label(null)
  const c = new Label(null)

  a.insertBefore(parent, null)
  b.insertAfter(parent, null)
  c.insertBefore(parent, null)

  t.ok(parent.getFirstChild() === b, 'after nothing is first')
  t.ok(parent.getLastChild() === c, 'before nothing is last')
})

test('takes every argument GTK requires', (t) => {
  const parent = new Fixed()
  const child = new Label(null)

  t.throws(() => child.insertBefore(parent), TypeError, 'a sibling or null')
  t.throws(() => child.measure(Orientation.HORIZONTAL), TypeError, 'a size or -1')
})

test('gives back what it was handed as the class of its type once its wrapper is gone', async (t) => {
  const window = new Window()
  const fixed = new Fixed()
  const viewport = new Viewport(null, null)
  const scroller = new ScrolledWindow()
  const view = new TextView()

  for (const ref of handOver(window, fixed, viewport, scroller, view)) await collect(ref)

  t.ok(window.child instanceof Label, 'the child of a window')
  t.equal(window.child.label, 'window', 'with its text')

  const child = fixed.getFirstChild()

  t.ok(child instanceof Label, 'an inserted child')
  t.equal(child.label, 'fixed', 'with its text')

  t.ok(fixed.layoutManager instanceof FrameLayout, 'a layout manager')
  t.deepStrictEqual(
    fixed.layoutManager.getLayoutChild(child).frame,
    { x: 1, y: 2, width: 3, height: 4 },
    'with the frame of the child'
  )

  t.ok(viewport.child instanceof Label, 'the child of a viewport')
  t.equal(viewport.child.label, 'viewport', 'with its text')

  t.ok(scroller.child instanceof Viewport, 'the child of a scrolled window')
  t.equal(scroller.child.child.label, 'scroller', 'with its child')

  t.ok(view.buffer instanceof TextBuffer, 'the buffer of a text view')
  t.equal(view.buffer.text, 'view', 'with its text')

  window.destroy()
})

function handOver(window, fixed, viewport, scroller, view) {
  const handed = {
    window: new Label('window'),
    fixed: new Label('fixed'),
    manager: new FrameLayout(),
    viewport: new Label('viewport'),
    scroller: new Viewport(null, null),
    scrolled: new Label('scroller'),
    buffer: new TextBuffer(null)
  }

  window.child = handed.window

  fixed.layoutManager = handed.manager
  handed.fixed.insertBefore(fixed, null)
  handed.manager.getLayoutChild(handed.fixed).frame = { x: 1, y: 2, width: 3, height: 4 }

  viewport.child = handed.viewport

  handed.scroller.child = handed.scrolled
  scroller.child = handed.scroller

  handed.buffer.text = 'view'
  view.buffer = handed.buffer

  return Object.values(handed).map((value) => new WeakRef(value))
}

test('measures only along an orientation, for a size or -1', (t) => {
  const label = new Label('Hello')

  t.throws(() => label.measure(2, -1), RangeError, 'not along another value')
  t.throws(() => label.measure(Orientation.HORIZONTAL, -2), RangeError, 'not for a size below -1')
})

test('adds a widget neither to itself nor within itself', (t) => {
  const a = new Fixed()
  const b = new Fixed()

  b.insertBefore(a, null)

  t.throws(() => a.insertBefore(a, null), Error, 'not to itself')
  t.throws(() => a.insertBefore(b, null), Error, 'not to its child')
  t.throws(() => a.insertAfter(b, null), Error, 'not after either')
  t.equal(a.parent, null, 'and stays where it was')
})

test('takes the arguments of the new function of a class', (t) => {
  t.equal(new Label('Hello').label, 'Hello', 'the text of a label')
  t.equal(new Label(null).label, '', 'or none')

  t.throws(() => new Label(), TypeError, 'the text of a label or null, not undefined')
  t.throws(() => new Viewport(null), TypeError, 'both adjustments of a viewport')
  t.throws(() => new Viewport(new Label(null), null), TypeError, 'an adjustment or null')
})

test('keeps the child it has when a new one is refused', (t) => {
  const window = new Window()
  const scroller = new ScrolledWindow()
  const viewport = new Viewport(null, null)
  const fixed = new Fixed()

  t.teardown(() => window.destroy())

  const kept = {
    window: new Label(null),
    scroller: new Viewport(null, null),
    viewport: new Label(null),
    fixed: new FrameLayout()
  }

  window.child = kept.window
  scroller.child = kept.scroller
  viewport.child = kept.viewport
  fixed.layoutManager = kept.fixed

  const wrong = new GestureClick()

  t.throws(() => {
    window.child = wrong
  }, TypeError)
  t.throws(() => {
    scroller.child = wrong
  }, TypeError)
  t.throws(() => {
    viewport.child = wrong
  }, TypeError)
  t.throws(() => {
    fixed.layoutManager = wrong
  }, TypeError)

  t.ok(window.child === kept.window, 'of a window')
  t.ok(scroller.child === kept.scroller, 'of a scrolled window')
  t.ok(viewport.child === kept.viewport, 'of a viewport')
  t.ok(fixed.layoutManager === kept.fixed, 'the layout manager of a widget')
})

test('cannot construct what GTK does not let you', (t) => {
  t.throws(() => new Widget(), TypeError, 'an abstract class')
  t.throws(() => new Display(), TypeError, 'a class whose instance GTK hands out')
})

test('sets the common properties', (t) => {
  const widget = new Label(null)

  t.equal(widget.visible, true, 'visible')
  t.equal(widget.sensitive, true, 'sensitive')
  t.equal(widget.canTarget, true, 'targetable')
  t.equal(widget.opacity, 1, 'opaque')

  widget.visible = false
  widget.sensitive = false
  widget.canTarget = false

  // GTK keeps opacity in eight bits, so this is a value it can hold exactly.
  widget.opacity = 0.2

  t.equal(widget.visible, false, 'hidden')
  t.equal(widget.sensitive, false, 'insensitive')
  t.equal(widget.canTarget, false, 'untargetable')
  t.equal(widget.opacity, 0.2, 'translucent')
})

test('sets the overflow', (t) => {
  const widget = new Fixed()

  widget.overflow = Overflow.HIDDEN

  t.equal(widget.overflow, Overflow.HIDDEN)

  widget.overflow = Overflow.VISIBLE

  t.equal(widget.overflow, Overflow.VISIBLE)
})

test('sets the size request', (t) => {
  const widget = new Fixed()

  t.equal(widget.widthRequest, -1, 'no width')
  t.equal(widget.heightRequest, -1, 'no height')

  widget.widthRequest = 30
  widget.heightRequest = 40

  t.equal(widget.widthRequest, 30, 'width')
  t.equal(widget.heightRequest, 40, 'height')

  const { minimum } = widget.measure(Orientation.HORIZONTAL, -1)

  t.equal(minimum, 30, 'measured')
})

test('adds and removes CSS classes', (t) => {
  const widget = new Label(null)

  t.equal(widget.hasCssClass('title'), false, 'not before')

  widget.addCssClass('title')

  t.equal(widget.hasCssClass('title'), true, 'added')

  widget.removeCssClass('title')

  t.equal(widget.hasCssClass('title'), false, 'removed')
})

test('measures for a size along the other axis', (t) => {
  const label = new Label(null)

  label.label = 'A string long enough to wrap onto more than one line when it is narrow'
  label.wrap = true

  const wide = label.measure(Orientation.VERTICAL, 1000)
  const narrow = label.measure(Orientation.VERTICAL, 100)

  t.deepStrictEqual(
    Object.keys(wide).sort(),
    ['minimum', 'minimumBaseline', 'natural', 'naturalBaseline'],
    'as named sizes'
  )
  t.ok(narrow.natural > wide.natural, 'taller when narrower')
})

test('is laid out in a window', async (t) => {
  const label = new Label(null)

  label.label = 'Hello'

  const window = await mount(t, label)

  t.ok(label.getNative() === window, 'the window is its native')
  t.ok(label.getWidth() > 0 && label.getHeight() > 0, 'has a size')
  t.ok(label.scaleFactor >= 1, 'a scale factor')
  t.ok(label.getFrameClock() !== null, 'a frame clock')

  const bounds = label.computeBounds(window)

  t.equal(bounds.width, label.getWidth(), 'the width it was given')
  t.equal(bounds.height, label.getHeight(), 'and the height')
  t.equal(label.computeBounds(new Label(null)), null, 'no bounds against an unrelated widget')
})

test('has no frame clock before it is realized', (t) => {
  t.equal(new Label(null).getFrameClock(), null)
})

test('sets the cursor', (t) => {
  const widget = new Label(null)

  t.equal(widget.cursor, null, 'none')

  widget.setCursorFromName('pointer')

  t.equal(widget.cursor.name, 'pointer', 'by name')

  widget.cursor = null

  t.equal(widget.cursor, null, 'cleared')
})

test('emits when it gains the keyboard focus', async (t) => {
  const view = new TextView()

  const window = await mount(t, view)

  // A widget only has the focus while its window is active, which without a
  // window manager it is only once it has asked for the focus itself.
  window.present()

  for (let i = 0; i < 100 && !window.isActive; i++) await frame()

  t.ok(window.isActive, 'active')

  let changes = 0

  view.on('notify::hasFocus', () => changes++)
  view.grabFocus()

  t.equal(view.hasFocus, true, 'focused')
  t.equal(changes, 1, 'emitted')
})
