const { test } = require('bare-tap')
const {
  EventControllerFocus,
  EventControllerMotion,
  EventSequenceState,
  FrameFixed,
  GestureClick,
  GestureDrag,
  InputSource,
  Label,
  PropagationPhase
} = require('..')
const { mount, place, round, Pointer } = require('./helpers')

test('adds and removes a controller', (t) => {
  const label = new Label(null)
  const click = new GestureClick()

  t.ok(label.addController(click) === label, 'returns the widget')
  t.ok(label.removeController(click) === label, 'and again')
})

test('adds a controller to one widget at a time', (t) => {
  const a = new Label(null)
  const b = new Label(null)
  const click = new GestureClick()

  a.addController(click)

  t.throws(() => b.addController(click), Error, 'not to another widget')
  t.throws(() => a.addController(click), Error, 'not twice')
  t.throws(() => b.removeController(click), Error, 'not removed from another widget')
  t.throws(() => a.addController(new Label(null)), TypeError, 'only a controller')

  a.removeController(click)

  t.ok(b.addController(click) === b, 'once removed')
})

test('changes no sequence outside an event', (t) => {
  const click = new GestureClick()

  t.equal(click.setState(EventSequenceState.CLAIMED), false, 'no sequence')
  t.throws(() => click.setState('claimed'), TypeError, 'a state value')
})

test('has no drag outside an event', (t) => {
  const drag = new GestureDrag()

  t.equal(drag.getStartPoint(), null, 'no start point')
  t.equal(drag.getOffset(), null, 'no offset')
})

test('sets the button of a gesture', (t) => {
  const click = new GestureClick()

  t.equal(click.button, 1, 'the primary button')

  click.button = 0

  t.equal(click.button, 0, 'any button')
})

test('sets the propagation phase', (t) => {
  const motion = new EventControllerMotion()

  t.equal(motion.propagationPhase, PropagationPhase.BUBBLE, 'bubble')

  motion.propagationPhase = PropagationPhase.CAPTURE

  t.equal(motion.propagationPhase, PropagationPhase.CAPTURE, 'capture')
})

test('has no device outside an event', (t) => {
  const focus = new EventControllerFocus()

  t.equal(focus.getCurrentEventDevice(), null)
})

async function setup(t, controller) {
  const root = new FrameFixed()
  const box = new FrameFixed()

  box.addController(controller)

  place(root, box, { x: 40, y: 30, width: 200, height: 150 })

  await mount(t, root)

  const pointer = new Pointer()

  t.teardown(() => pointer.destroy())

  return { box, pointer }
}

test('reports a click with the pointer', async (t) => {
  const click = new GestureClick()
  const { box, pointer } = await setup(t, click)

  const events = []
  const sources = []

  click.on('pressed', () => sources.push(click.getCurrentEventDevice().source))
  click.on('pressed', (presses, x, y) => events.push(['pressed', presses, round(x), round(y)]))
  click.on('released', (presses, x, y) => events.push(['released', presses, round(x), round(y)]))

  await pointer.tap(box, 10, 20)

  t.deepStrictEqual(events, [
    ['pressed', 1, 10, 20],
    ['released', 1, 10, 20]
  ])
  t.deepStrictEqual(sources, [InputSource.MOUSE], 'from a mouse')
})

test('counts a double click with the pointer', async (t) => {
  const click = new GestureClick()
  const { box, pointer } = await setup(t, click)

  const presses = []

  click.on('pressed', (count) => presses.push(count))

  await pointer.tap(box, 10, 20)
  await pointer.tap(box, 10, 20)

  t.deepStrictEqual(presses, [1, 2])
})

test('reports a drag with the pointer', async (t) => {
  const drag = new GestureDrag()
  const { box, pointer } = await setup(t, drag)

  const events = []

  drag.on('dragBegin', (x, y) => events.push(['dragBegin', round(x), round(y)]))
  drag.on('dragUpdate', (x, y) => {
    const start = drag.getStartPoint()
    const offset = drag.getOffset()

    events.push(['dragUpdate', round(x), round(y)])
    events.push(['points', round(start.x), round(start.y), round(offset.x), round(offset.y)])
  })
  drag.on('dragEnd', (x, y) => events.push(['dragEnd', round(x), round(y)]))

  await pointer.down(box, 10, 10)
  await pointer.move(box, 50, 40)
  await pointer.move(box, 90, 70)
  await pointer.up()

  t.deepStrictEqual(events.slice(0, 1), [['dragBegin', 10, 10]], 'began')
  t.deepStrictEqual(
    events.slice(-3),
    [
      ['dragUpdate', 80, 60],
      ['points', 10, 10, 80, 60],
      ['dragEnd', 80, 60]
    ],
    'ended at the offset'
  )
})

test('cancels a gesture whose sequence another claims', async (t) => {
  const inner = new GestureDrag()
  const outer = new GestureDrag()
  const { box, pointer } = await setup(t, inner)

  box.parent.addController(outer)

  const events = []

  inner.on('dragBegin', () => events.push('inner begin'))
  inner.on('cancel', (sequence) => events.push(['inner cancel', sequence]))
  outer.on('dragBegin', () => {
    events.push('outer begin')

    outer.setState(EventSequenceState.CLAIMED)
  })

  await pointer.down(box, 10, 10)
  await pointer.up()

  t.deepStrictEqual(events.slice(0, 3), ['inner begin', 'outer begin', ['inner cancel', null]])
})

test('reports motion with the pointer', async (t) => {
  const motion = new EventControllerMotion()
  const { box, pointer } = await setup(t, motion)

  const events = []

  motion.on('enter', (x, y) => events.push(['enter', round(x), round(y)]))
  motion.on('motion', (x, y) => events.push(['motion', round(x), round(y)]))

  // The cursor stays where the last test left it, so it is moved outside the
  // box first to have it enter.
  await pointer.tap(box, -20, -20)
  await pointer.down(box, 10, 10)
  await pointer.move(box, 50, 40)
  await pointer.up()

  t.ok(
    events.some(([name]) => name === 'enter'),
    'entered'
  )
  t.deepStrictEqual(
    events.filter(([name]) => name === 'motion').slice(-1),
    [['motion', 50, 40]],
    'moved to the point'
  )
})
