const { test } = require('bare-tap')
const {
  Entry,
  EventControllerFocus,
  Fixed,
  FrameFixed,
  Label,
  Spinner,
  Switch,
  TextBuffer,
  TextView,
  EllipsizeMode,
  InputHints,
  InputPurpose,
  Justification,
  Orientation,
  PangoWrapMode,
  WrapMode
} = require('..')
const { collect, frame, mount, place, Pointer } = require('./helpers')

test('sets the text of a label', (t) => {
  const label = new Label(null)

  t.equal(label.label, '', 'empty')

  label.label = 'Grüße 👋'

  t.equal(label.label, 'Grüße 👋', 'round trips non-ASCII text')

  label.setMarkup('<b>Bold</b>')

  t.equal(label.label, '<b>Bold</b>', 'with its markup')
})

test('sets how a label wraps and aligns', (t) => {
  const label = new Label(null)

  label.wrap = true
  label.wrapMode = PangoWrapMode.CHAR
  label.justify = Justification.CENTER
  label.ellipsize = EllipsizeMode.END
  label.lines = 2
  label.xalign = 0
  label.yalign = 1

  t.equal(label.wrap, true, 'wrap')
  t.equal(label.wrapMode, PangoWrapMode.CHAR, 'wrap mode')
  t.equal(label.justify, Justification.CENTER, 'justify')
  t.equal(label.ellipsize, EllipsizeMode.END, 'ellipsize')
  t.equal(label.lines, 2, 'lines')
  t.equal(label.xalign, 0, 'x alignment')
  t.equal(label.yalign, 1, 'y alignment')
})

test('grows a label with its text', (t) => {
  const label = new Label(null)

  label.label = 'A'

  const short = label.measure(Orientation.HORIZONTAL, -1)

  label.label = 'A much longer string'

  const long = label.measure(Orientation.HORIZONTAL, -1)

  t.ok(long.natural > short.natural)
})

test('emits when the text of an entry changes', (t) => {
  const entry = new Entry()

  const events = []

  entry.on('changed', () => events.push('changed'))
  entry.on('insertText', (text, length, position) =>
    events.push(['insertText', text, length, position])
  )
  entry.on('deleteText', (start, end) => events.push(['deleteText', start, end]))

  entry.text = 'Hello'

  t.equal(entry.text, 'Hello', 'text')
  t.ok(events.includes('changed'), 'changed')
  t.deepStrictEqual(
    events.find((event) => event[0] === 'insertText'),
    ['insertText', 'Hello', 5, 0],
    'inserted'
  )

  entry.text = ''

  t.deepStrictEqual(
    events.find((event) => event[0] === 'deleteText'),
    ['deleteText', 0, -1],
    'deleted to the end'
  )
})

test('emits when the caret of an entry moves', (t) => {
  const entry = new Entry()

  entry.text = 'Hello'

  let moves = 0

  entry.on('notify::cursorPosition', () => moves++)
  t.ok(entry.setPosition(2) === entry, 'chains')

  t.equal(entry.cursorPosition, 2, 'moved')
  t.equal(moves, 1, 'emitted')
})

test('stops reporting once nothing listens', (t) => {
  const entry = new Entry()

  let changes = 0

  const onchanged = () => changes++

  entry.on('changed', onchanged)
  entry.text = 'a'
  entry.off('changed', onchanged)
  entry.text = 'b'

  t.equal(changes, 1)
})

test('selects a region of an entry', async (t) => {
  const entry = new Entry()

  await mount(t, entry)

  entry.text = 'Hello'
  entry.grabFocusWithoutSelecting()
  entry.selectRegion(1, 3)

  t.deepStrictEqual(
    entry.getSelectionBounds(),
    { result: true, startPos: 1, endPos: 3 },
    'selected'
  )

  entry.selectRegion(2, 2)

  t.deepStrictEqual(
    entry.getSelectionBounds(),
    { result: false, startPos: 2, endPos: 2 },
    'nothing selected, at the caret'
  )

  entry.selectRegion(0, -1)

  t.deepStrictEqual(
    entry.getSelectionBounds(),
    { result: true, startPos: 0, endPos: 5 },
    'to the end'
  )
})

test('sets the hints of an entry', (t) => {
  const entry = new Entry()

  t.equal(entry.editable, true, 'editable')
  t.equal(entry.visibility, true, 'visible text')
  t.equal(entry.placeholderText, null, 'no placeholder')
  t.equal(entry.inputPurpose, InputPurpose.FREE_FORM, 'free form')

  entry.editable = false
  entry.visibility = false
  entry.placeholderText = 'Email'
  entry.inputPurpose = InputPurpose.EMAIL
  entry.inputHints = InputHints.NO_SPELLCHECK | InputHints.EMOJI
  entry.xalign = 1

  t.equal(entry.editable, false, 'not editable')
  t.equal(entry.visibility, false, 'hidden text')
  t.equal(entry.placeholderText, 'Email', 'placeholder')
  t.equal(entry.inputPurpose, InputPurpose.EMAIL, 'purpose')
  t.equal(entry.inputHints, InputHints.NO_SPELLCHECK | InputHints.EMOJI, 'hints')
  t.equal(entry.xalign, 1, 'alignment')

  entry.placeholderText = null
})

test('reports focus moving between entries', async (t) => {
  const parent = new Fixed()
  const a = new Entry()
  const b = new Entry()

  a.insertBefore(parent, null)
  b.insertBefore(parent, null)

  const events = []

  // An entry hands the focus to the text inside it, so it is never the focus
  // widget itself. The controller is added before the entries are shown, as a
  // window that lost its focus widget gives the focus to the first one.
  const focus = new EventControllerFocus()

  a.addController(focus)

  focus.on('enter', () => events.push('enter'))
  focus.on('leave', () => events.push('leave'))

  await mount(t, parent)

  t.equal(a.grabFocus(), true, 'took the focus')

  await frame()

  b.grabFocus()

  await frame()

  t.deepStrictEqual(events, ['enter', 'leave'])
})

test('focuses an entry with the pointer', async (t) => {
  const root = new FrameFixed()
  const entry = new Entry()

  place(root, entry, { x: 40, y: 30, width: 200, height: 40 })

  // An entry hands the focus to the text inside it, so the controller is added
  // before it is shown.
  const focus = new EventControllerFocus()

  entry.addController(focus)

  const events = []

  focus.on('enter', () => events.push('enter'))

  await mount(t, root)

  const pointer = new Pointer()

  t.teardown(() => pointer.destroy())

  await pointer.tap(entry)

  t.deepStrictEqual(events, ['enter'])
})

test('emits when a switch is toggled', (t) => {
  const toggle = new Switch()

  let changes = 0

  toggle.on('notify::active', () => changes++)

  t.equal(toggle.active, false, 'off')

  toggle.active = true

  t.equal(toggle.active, true, 'on')
  t.equal(changes, 1, 'emitted for a change from code')

  toggle.active = true

  t.equal(changes, 1, 'not for the same value')
})

test('toggles a switch with the pointer', async (t) => {
  const root = new FrameFixed()
  const toggle = new Switch()

  const { natural: width } = toggle.measure(Orientation.HORIZONTAL, -1)
  const { natural: height } = toggle.measure(Orientation.VERTICAL, -1)

  place(root, toggle, { x: 40, y: 30, width, height })

  await mount(t, root)

  const pointer = new Pointer()

  t.teardown(() => pointer.destroy())

  let changes = 0

  toggle.on('notify::active', () => changes++)

  await pointer.tap(toggle)

  // A switch only changes once its animation has finished.
  for (let i = 0; i < 30 && changes === 0; i++) await frame()

  t.equal(changes, 1, 'changed')
  t.equal(toggle.active, true, 'on')
})

test('spins a spinner', (t) => {
  const spinner = new Spinner()

  t.equal(spinner.spinning, false, 'still')

  spinner.spinning = true

  t.equal(spinner.spinning, true, 'spinning')
})

test('edits the buffer of a text view', (t) => {
  const view = new TextView()
  const buffer = view.buffer

  t.ok(view.buffer === buffer, 'same buffer wrapper')

  const events = []

  buffer.on('changed', () => events.push(['changed']))
  buffer.on('insertText', (location, text, len) => events.push(['insertText', location, text, len]))
  buffer.on('deleteRange', (start, end) => events.push(['deleteRange', start, end]))

  buffer.text = 'Hello\nWorld'

  t.equal(buffer.text, 'Hello\nWorld', 'text')
  t.ok(
    events.some(([name]) => name === 'changed'),
    'changed'
  )
  t.deepStrictEqual(
    events.find(([name]) => name === 'insertText'),
    ['insertText', 0, 'Hello\nWorld', 11],
    'inserted'
  )

  buffer.text = ''

  t.deepStrictEqual(
    events.find(([name]) => name === 'deleteRange'),
    ['deleteRange', 0, 11],
    'deleted'
  )
})

test('keeps reporting changes to a buffer while something listens', async (t) => {
  const ref = new WeakRef({})
  const view = new TextView()

  let changes = 0

  view.buffer.on('changed', () => changes++)

  await collect(ref)

  view.buffer.text = 'Hello'

  t.equal(changes, 1)
})

test('sets the buffer of a text view', (t) => {
  const view = new TextView()
  const buffer = new TextBuffer(null)

  buffer.text = 'Hello'
  view.buffer = buffer

  t.ok(view.buffer === buffer, 'same buffer wrapper')

  view.buffer = null

  t.ok(view.buffer !== buffer, 'a new buffer')
  t.equal(view.buffer.text, '', 'that is empty')

  t.throws(
    () => {
      view.buffer = new Label(null)
    },
    TypeError,
    'a buffer or null'
  )
  t.throws(() => new TextBuffer(), TypeError, 'a tag table or null, not undefined')
})

test('selects a range of a text buffer', (t) => {
  const buffer = new TextView().buffer

  buffer.text = 'Hello\nWorld'
  buffer.selectRange(8, 2)

  t.deepStrictEqual(buffer.getSelectionBounds(), { result: true, start: 2, end: 8 }, 'selected')
  t.equal(buffer.cursorPosition, 8, 'with the caret at the insertion point')

  buffer.selectRange(3, 3)

  t.deepStrictEqual(
    buffer.getSelectionBounds(),
    { result: false, start: 3, end: 3 },
    'nothing selected, at the caret'
  )
})

test('sets the hints of a text view', (t) => {
  const view = new TextView()

  t.equal(view.editable, true, 'editable')

  view.editable = false
  view.wrapMode = WrapMode.WORD_CHAR
  view.justification = Justification.RIGHT
  view.inputPurpose = InputPurpose.URL
  view.inputHints = InputHints.NO_SPELLCHECK

  t.equal(view.editable, false, 'not editable')
  t.equal(view.wrapMode, WrapMode.WORD_CHAR, 'wrap mode')
  t.equal(view.justification, Justification.RIGHT, 'justification')
  t.equal(view.inputPurpose, InputPurpose.URL, 'purpose')
  t.equal(view.inputHints, InputHints.NO_SPELLCHECK, 'hints')
})
