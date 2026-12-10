const { test } = require('bare-tap')
const {
  Adjustment,
  Fixed,
  Label,
  PolicyType,
  ScrollablePolicy,
  ScrolledWindow,
  Viewport
} = require('..')
const { mount } = require('./helpers')

function scrolling() {
  const scroller = new ScrolledWindow()
  const viewport = new Viewport(null, null)
  const content = new Fixed()

  content.widthRequest = 1000
  content.heightRequest = 2000

  viewport.child = content
  scroller.child = viewport

  return { scroller, viewport, content }
}

test('holds its child', (t) => {
  const { scroller, viewport, content } = scrolling()

  t.ok(scroller.child === viewport, 'the viewport')
  t.ok(viewport.child === content, 'the content')

  viewport.child = null

  t.equal(viewport.child, null, 'removed')
})

test('has an adjustment for each axis', (t) => {
  const { scroller } = scrolling()

  t.ok(scroller.hadjustment === scroller.hadjustment, 'horizontal')
  t.ok(scroller.vadjustment === scroller.vadjustment, 'vertical')
  t.ok(scroller.hadjustment !== scroller.vadjustment, 'one for each axis')
})

test('takes adjustments of its own', (t) => {
  const scroller = new ScrolledWindow()
  const adjustment = new Adjustment(10, 0, 100, 1, 10, 20)

  t.equal(adjustment.value, 10, 'value')

  adjustment.upper = 200

  t.equal(adjustment.upper, 200, 'upper')

  scroller.vadjustment = adjustment

  t.ok(scroller.vadjustment === adjustment, 'same adjustment wrapper')

  scroller.vadjustment = null

  t.ok(scroller.vadjustment !== adjustment, 'a new adjustment')

  t.throws(() => new Adjustment(10, 0, 100), TypeError, 'every value')
  t.throws(
    () => {
      scroller.hadjustment = new Label(null)
    },
    TypeError,
    'an adjustment or null'
  )
})

test('scrolls by moving an adjustment', async (t) => {
  const { scroller } = scrolling()

  await mount(t, scroller)

  const adjustment = scroller.vadjustment

  t.equal(adjustment.upper, 2000, 'the height of the content')

  const values = []

  adjustment.on('valueChanged', () => values.push(adjustment.value))
  adjustment.value = 100

  t.equal(adjustment.value, 100, 'scrolled')
  t.deepStrictEqual(values, [100], 'emitted')

  adjustment.value = 1e6

  t.equal(adjustment.value, 2000 - scroller.getHeight(), 'clamped to the end')
})

test('sets the policies', (t) => {
  const { scroller, viewport } = scrolling()

  scroller.hscrollbarPolicy = PolicyType.EXTERNAL
  scroller.vscrollbarPolicy = PolicyType.NEVER

  t.equal(scroller.hscrollbarPolicy, PolicyType.EXTERNAL, 'horizontal scroll bar')
  t.equal(scroller.vscrollbarPolicy, PolicyType.NEVER, 'vertical scroll bar')

  viewport.hscrollPolicy = ScrollablePolicy.NATURAL
  viewport.vscrollPolicy = ScrollablePolicy.MINIMUM

  t.equal(viewport.hscrollPolicy, ScrollablePolicy.NATURAL, 'horizontal')
  t.equal(viewport.vscrollPolicy, ScrollablePolicy.MINIMUM, 'vertical')
})

test('takes only a number as the value of an adjustment', (t) => {
  const scroller = new ScrolledWindow()

  t.throws(() => {
    scroller.vadjustment.value = '100'
  }, TypeError)
})
