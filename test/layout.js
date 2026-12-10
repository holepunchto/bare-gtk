const { test } = require('bare-tap')
const { Fixed, FrameFixed, FrameLayout, Label, Switch } = require('..')
const { collect, frame, mount } = require('./helpers')

test('gives back its layout manager', (t) => {
  const fixed = new FrameFixed()
  const manager = fixed.layoutManager

  t.ok(manager instanceof FrameLayout, 'a frame layout')
  t.ok(fixed.layoutManager === manager, 'same wrapper')
})

test('uses a layout manager for one widget at a time', (t) => {
  const a = new FrameFixed()
  const b = new Fixed()
  const manager = a.layoutManager

  t.throws(
    () => {
      b.layoutManager = manager
    },
    Error,
    'not for another widget'
  )
  t.throws(
    () => {
      a.layoutManager = manager
    },
    Error,
    'not twice'
  )

  a.layoutManager = null
  b.layoutManager = manager

  t.ok(b.layoutManager === manager, 'once let go')
})

test('places a child at its frame', async (t) => {
  const fixed = new FrameFixed()
  const child = new Label(null)

  child.insertBefore(fixed, null)

  const layout = fixed.layoutManager.getLayoutChild(child)

  t.ok(layout.childWidget === child, 'the layout child knows its widget')
  t.ok(fixed.layoutManager.getLayoutChild(child) === layout, 'same wrapper')

  layout.frame = { x: 10, y: 20, width: 30, height: 40 }

  t.deepStrictEqual(layout.frame, { x: 10, y: 20, width: 30, height: 40 }, 'frame')

  await mount(t, fixed)

  t.deepStrictEqual(child.computeBounds(fixed), { x: 10, y: 20, width: 30, height: 40 }, 'placed')
  t.deepStrictEqual(child.computePoint(fixed, 5, 6), { x: 15, y: 26 }, 'a point within it')
  t.equal(child.computePoint(new FrameFixed(), 0, 0), null, 'no point in an unrelated widget')
})

test('emits the size it is laid out at', async (t) => {
  const fixed = new FrameFixed()

  const sizes = []

  fixed.layoutManager.on('resize', (width, height) => sizes.push([width, height]))

  await mount(t, fixed)

  t.ok(sizes.length > 0, 'laid out')
  t.deepStrictEqual(sizes[sizes.length - 1], [fixed.getWidth(), fixed.getHeight()], 'at its size')
})

test('applies frames set while laying out', async (t) => {
  const fixed = new FrameFixed()
  const child = new Label(null)

  child.insertBefore(fixed, null)

  const layout = fixed.layoutManager.getLayoutChild(child)

  fixed.layoutManager.on('resize', (width, height) => {
    layout.frame = { x: 0, y: 0, width: width / 2, height: height / 2 }
  })

  await mount(t, fixed)

  t.equal(child.getWidth(), fixed.getWidth() / 2, 'half the width')
  t.equal(child.getHeight(), fixed.getHeight() / 2, 'half the height')
})

test('lets a listener replace its layout manager while laying out', async (t) => {
  const fixed = new FrameFixed()
  const next = new FrameLayout()
  const sizes = []

  next.on('resize', (width, height) => {
    sizes.push([width, height])

    fixed.layoutManager = null
  })

  fixed.layoutManager.on('resize', () => {
    fixed.layoutManager = next
  })

  await mount(t, fixed)

  for (let i = 0; i < 10 && sizes.length === 0; i++) await frame()

  t.deepStrictEqual(sizes, [[fixed.getWidth(), fixed.getHeight()]], 'laid out by the new one')
  t.equal(fixed.layoutManager, null, 'let go of by the new one')

  const last = new FrameLayout()
  const child = new Label(null)

  fixed.layoutManager = last

  child.insertBefore(fixed, null)

  last.getLayoutChild(child).frame = { x: 10, y: 20, width: 30, height: 40 }

  await frame()

  t.deepStrictEqual(
    child.computeBounds(fixed),
    { x: 10, y: 20, width: 30, height: 40 },
    'placed by the last one'
  )
})

test('gives a layout child only for a child of its widget', (t) => {
  const fixed = new FrameFixed()
  const child = new Label(null)

  child.insertBefore(fixed, null)

  t.throws(
    () => new FrameFixed().layoutManager.getLayoutChild(child),
    Error,
    'not of another widget'
  )
  t.throws(() => new FrameLayout().getLayoutChild(child), Error, 'not without a widget')

  const toggle = new Switch()

  t.throws(
    () => toggle.layoutManager.getLayoutChild(toggle.getFirstChild()),
    Error,
    'not from a layout manager without layout children'
  )
})

test('moves a child with a transform', async (t) => {
  const fixed = new FrameFixed()
  const child = new Label(null)

  child.insertBefore(fixed, null)

  const layout = fixed.layoutManager.getLayoutChild(child)

  layout.frame = { x: 10, y: 10, width: 20, height: 20 }

  await mount(t, fixed)

  // prettier-ignore
  layout.transform = [
    1, 0, 0, 0,
    0, 1, 0, 0,
    0, 0, 1, 0,
    5, 15, 0, 1
  ]

  await frame()

  t.deepStrictEqual(
    layout.transform,
    [1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 5, 15, 0, 1],
    'holds the transform'
  )
  t.deepStrictEqual(child.computeBounds(fixed), { x: 15, y: 25, width: 20, height: 20 }, 'bounds')
  t.deepStrictEqual(child.computePoint(fixed, 2, 3), { x: 17, y: 28 }, 'a point within it')
})

test('lays out a child of a plain fixed through its layout manager', (t) => {
  const fixed = new Fixed()
  const child = new Label(null)

  child.insertBefore(fixed, null)

  t.ok(fixed.layoutManager.getLayoutChild(child).childWidget === child, 'the layout child')
})

test('takes only numbers for a point and a transform', (t) => {
  const fixed = new FrameFixed()
  const child = new Label(null)

  child.insertBefore(fixed, null)

  const layout = fixed.layoutManager.getLayoutChild(child)

  t.throws(() => child.computePoint(fixed, '1', 0), TypeError, 'a point')
  t.throws(
    () => {
      layout.transform = 'none'
    },
    TypeError,
    'a transform'
  )
  t.throws(
    () => {
      layout.transform = [1, 0, 0, 1]
    },
    TypeError,
    'a transform of too few numbers'
  )

  t.throws(
    () => {
      layout.frame = { x: 0, y: 0, width: 10 }
    },
    TypeError,
    'a frame without a height'
  )

  t.equal(layout.transform, null, 'no transform after a refused one')
})

test('outlives its manager and its widget', async (t) => {
  const { layout, refs } = orphaned()

  for (const ref of refs) await collect(ref)

  // GTK lets go of what a collected wrapper held on a later turn of its loop.
  await frame()

  layout.frame = { x: 0, y: 0, width: 10, height: 10 }

  t.deepStrictEqual(layout.frame, { x: 0, y: 0, width: 10, height: 10 }, 'keeps its frame')
  t.equal(layout.childWidget, null, 'has no widget')
})

function orphaned() {
  const fixed = new FrameFixed()
  const child = new Label('Hello')

  child.insertBefore(fixed, null)

  const layout = fixed.layoutManager.getLayoutChild(child)

  return { layout, refs: [new WeakRef(fixed), new WeakRef(child)] }
}
