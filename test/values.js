const { test } = require('bare-tap')
const {
  Cancellable,
  ContentFormats,
  CssProvider,
  Cursor,
  Display,
  Label,
  Layout,
  Orientation,
  Picture,
  Settings,
  StyleContext,
  Texture,
  Window,
  STYLE_PROVIDER_PRIORITY_USER
} = require('..')
const { collect, frame, mount } = require('./helpers')

const fixture = require.asset('./fixtures/image.png', __filename)

test('creates a cursor by name', (t) => {
  const fallback = Cursor.newFromName('default', null)
  const cursor = Cursor.newFromName('pointer', fallback)

  t.equal(cursor.name, 'pointer', 'name')
  t.ok(cursor.fallback === fallback, 'same fallback wrapper')
  t.equal(cursor.texture, null, 'no texture')
})

test('creates a cursor from a texture', (t) => {
  const texture = Texture.newFromFilename(fixture)
  const fallback = Cursor.newFromName('default', null)
  const cursor = Cursor.newFromTexture(texture, 4, 2, fallback)

  t.ok(cursor.texture === texture, 'same texture wrapper')
  t.ok(cursor.fallback === fallback, 'same fallback wrapper')
  t.equal(cursor.hotspotX, 4, 'horizontal hotspot')
  t.equal(cursor.hotspotY, 2, 'vertical hotspot')

  t.throws(
    () => Cursor.newFromTexture(texture, texture.width, 0, null),
    RangeError,
    'a hotspot within the texture'
  )
  t.throws(() => Cursor.newFromTexture(fallback, 0, 0, null), TypeError, 'a texture')
  t.throws(() => Cursor.newFromTexture(texture, 0, 0, texture), TypeError, 'a cursor or null')
})

test('shows a paintable in a picture', (t) => {
  const picture = new Picture()
  const texture = Texture.newFromFilename(fixture)

  t.equal(picture.paintable, null, 'nothing at first')

  picture.paintable = texture

  t.ok(picture.paintable === texture, 'same texture wrapper')

  picture.paintable = null

  t.equal(picture.paintable, null, 'nothing again')

  t.throws(
    () => {
      picture.paintable = undefined
    },
    TypeError,
    'a paintable or null, not undefined'
  )
  t.throws(
    () => {
      picture.paintable = new Label(null)
    },
    TypeError,
    'a paintable'
  )
})

test('gives back a paintable as the nearest of its types that is bound', async (t) => {
  const picture = new Picture()
  const { ref, width } = showTexture(picture)

  await collect(ref)

  const paintable = picture.paintable

  t.ok(paintable instanceof Texture, 'a texture')
  t.equal(paintable.width, width, 'the same one')
})

function showTexture(picture) {
  const texture = Texture.newFromFilename(fixture)

  picture.paintable = texture

  return { ref: new WeakRef(texture), width: texture.width }
}

test('fails to read a missing image', (t) => {
  try {
    Texture.newFromFilename('/no/such/file.png')

    t.fail('read')
  } catch (err) {
    t.equal(err.domain, 'g-io-error-quark', 'domain')
    t.equal(err.code, 1, 'code, as G_IO_ERROR_NOT_FOUND')
  }
})

test('applies a style sheet to the display', async (t) => {
  const display = Display.getDefault()
  const provider = new CssProvider()
  const label = new Label(null)

  provider.loadFromData('label.wide { padding: 0 50px; }')

  label.label = 'A'
  label.addCssClass('wide')

  await mount(t, label)

  const before = label.measure(Orientation.HORIZONTAL, -1).natural

  StyleContext.addProviderForDisplay(display, provider, STYLE_PROVIDER_PRIORITY_USER)

  t.teardown(() => StyleContext.removeProviderForDisplay(display, provider))

  // A new style sheet is applied on the next frame.
  await frame()

  const after = label.measure(Orientation.HORIZONTAL, -1).natural

  t.equal(after, before + 100)
})

test('round trips text through the clipboard', async (t) => {
  const clipboard = Display.getDefault().getClipboard()

  t.ok(Display.getDefault().getClipboard() === clipboard, 'same wrapper')

  clipboard.setText('bare-gtk')

  const { formats } = clipboard

  t.ok(formats.getMimeTypes().includes('text/plain'), 'holds text')
  t.equal(formats.containMimeType('text/plain'), true, 'contains text')
  t.ok(clipboard.formats === formats, 'same formats wrapper')

  t.equal(await clipboard.readTextAsync(null), 'bare-gtk')
})

test('makes formats from mime types', (t) => {
  const formats = new ContentFormats(['text/plain', 'image/png'])

  t.deepStrictEqual(formats.getMimeTypes(), ['text/plain', 'image/png'], 'in order')
  t.equal(formats.containMimeType('image/png'), true, 'contains each')
  t.equal(formats.containMimeType('text/html'), false, 'and no other')

  t.deepStrictEqual(new ContentFormats(null).getMimeTypes(), [], 'none from null')

  t.throws(() => new ContentFormats(), TypeError, 'an array, not undefined')
  t.throws(() => new ContentFormats([1]), TypeError, 'of strings')
})

test('rejects a cancelled read of the clipboard', async (t) => {
  const clipboard = Display.getDefault().getClipboard()
  const cancellable = new Cancellable()

  clipboard.setText('bare-gtk')

  cancellable.cancel()

  t.equal(cancellable.isCancelled(), true, 'cancelled')

  try {
    await clipboard.readTextAsync(cancellable)

    t.fail('read')
  } catch (err) {
    t.equal(err.domain, 'g-io-error-quark', 'domain')
    t.equal(err.code, 19, 'code, as G_IO_ERROR_CANCELLED')
  }
})

test('takes only a cancellable or null to read the clipboard', (t) => {
  t.throws(() => Display.getDefault().getClipboard().readTextAsync(new Label(null)), TypeError)
})

test('has a separate primary clipboard', (t) => {
  const display = Display.getDefault()

  t.ok(display.getPrimaryClipboard() !== display.getClipboard())
})

test('reads the desktop settings', (t) => {
  const settings = Settings.getDefault()

  t.ok(Settings.getDefault() === settings, 'same wrapper')
  t.equal(typeof settings.applicationPreferDarkTheme, 'boolean', 'a theme preference')
  t.equal(typeof settings.xftDpi, 'number', 'a font resolution')
})

test('keeps reporting changes to the settings while something listens', async (t) => {
  const ref = new WeakRef({})

  let changes = 0

  const onchange = () => changes++

  Settings.getDefault().on('notify::xftDpi', onchange)

  await collect(ref)

  const settings = Settings.getDefault()
  const dpi = settings.xftDpi

  settings.xftDpi = dpi === 98304 ? 101376 : 98304
  settings.xftDpi = dpi

  settings.off('notify::xftDpi', onchange)

  t.equal(changes, 2)
})

test('lets go of the settings once nothing listens', async (t) => {
  await collect(listenedTo(Settings.getDefault()))

  t.pass('collected')
})

function listenedTo(settings) {
  const onchange = () => {}

  settings.on('notify::xftDpi', onchange).off('notify::xftDpi', onchange)

  return new WeakRef(settings)
}

test('rejects a string that holds a NUL', (t) => {
  const window = new Window()
  const layout = new Layout(new Label(null).getPangoContext())

  window.title = 'Hello'
  layout.setMarkup('<b>Hello</b>')

  t.throws(
    () => {
      window.title = 'Hello\0World'
    },
    TypeError,
    'a title'
  )
  t.throws(() => layout.setMarkup('<b>Hello\0World</b>'), TypeError, 'markup')

  t.equal(window.title, 'Hello', 'title unchanged')
  t.equal(layout.text, 'Hello', 'text unchanged')
})
