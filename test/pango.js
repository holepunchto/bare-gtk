const { test } = require('bare-tap')
const { Context, FontDescription, Label, Layout, PangoWrapMode, SCALE } = require('..')

const TEXT = 'The quick brown fox jumps over the lazy dog'

function layout() {
  return new Layout(new Label(null).getPangoContext())
}

test('wraps a layout at its width', (t) => {
  const wide = layout()
  const narrow = layout()

  wide.text = TEXT
  narrow.text = TEXT

  narrow.wrap = PangoWrapMode.WORD
  narrow.width = 60 * SCALE

  t.equal(wide.width, -1, 'no limit by default')
  t.equal(narrow.width, 60 * SCALE, 'width')
  t.equal(narrow.wrap, PangoWrapMode.WORD, 'wrap')

  t.equal(wide.getLineCount(), 1, 'one line without a limit')
  t.ok(narrow.getLineCount() > 1, 'more lines when narrower')

  const size = narrow.getPixelSize()

  t.deepStrictEqual(Object.keys(size).sort(), ['height', 'width'], 'size')
  t.ok(size.width <= 60, 'fits the width')
  t.ok(size.height > wide.getPixelSize().height, 'taller')
})

test('lays out markup', (t) => {
  const plain = layout()
  const marked = layout()

  plain.text = 'Hello'
  marked.setMarkup('<big>Hello</big>')

  t.equal(marked.text, 'Hello', 'text without the markup')
  t.ok(marked.getPixelSize().width > plain.getPixelSize().width, 'wider')
})

test('sets the font of a layout', (t) => {
  const context = new Label(null).getPangoContext()
  const text = new Layout(context)

  text.text = 'Hello'

  const before = text.getPixelSize()

  t.equal(text.fontDescription, null, 'the font of the context by default')

  const font = context.fontDescription.copy()

  font.family = 'Monospace'
  font.setAbsoluteSize(40 * SCALE)

  text.fontDescription = font

  t.equal(text.fontDescription.family, 'Monospace', 'family')
  t.ok(text.getPixelSize().height > before.height, 'taller when larger')

  text.fontDescription = null

  t.equal(text.fontDescription, null, 'reset')
  t.deepStrictEqual(text.getPixelSize(), before, 'back to the font of the context')
})

test('sets the font of a context', (t) => {
  const context = new Label(null).getPangoContext()
  const text = new Layout(context)

  text.text = 'Hello'

  const before = text.getPixelSize()

  const font = context.fontDescription

  font.setAbsoluteSize(40 * SCALE)

  context.fontDescription = font

  const after = new Layout(context)

  after.text = 'Hello'

  t.ok(after.getPixelSize().height > before.height)
})

test('makes a context of its own', (t) => {
  const context = new Context()
  const font = new FontDescription()

  font.family = 'Monospace'

  context.fontDescription = font

  t.equal(context.fontDescription.family, 'Monospace')
})

test('copies a font description', (t) => {
  const font = new FontDescription()

  t.equal(font.family, null, 'no family')

  font.family = 'Sans'

  const copy = font.copy()

  copy.family = 'Serif'

  t.equal(font.family, 'Sans', 'original unchanged')
  t.equal(copy.family, 'Serif', 'copy changed')
})

test('takes only the types Pango does', (t) => {
  const label = new Label(null)
  const text = layout()

  t.throws(() => new Layout(null), TypeError, 'a context, not null')
  t.throws(() => new Layout(label), TypeError, 'a context, not a widget')
  t.throws(
    () => {
      text.fontDescription = undefined
    },
    TypeError,
    'a font or null, not undefined'
  )
  t.throws(
    () => {
      text.fontDescription = label
    },
    TypeError,
    'a font, not a widget'
  )
  t.throws(
    () => {
      label.getPangoContext().fontDescription = null
    },
    TypeError,
    'a font for a context, not null'
  )
  t.throws(
    () => {
      new FontDescription().family = null
    },
    TypeError,
    'a family, not null'
  )
  t.throws(
    () => {
      text.text = null
    },
    TypeError,
    'text, not null'
  )
  t.throws(
    () => {
      text.width = '100'
    },
    TypeError,
    'a width in numbers'
  )
})
