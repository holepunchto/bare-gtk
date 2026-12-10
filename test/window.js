const { test } = require('bare-tap')
const X11 = require('bare-x11')
const {
  Application,
  ButtonsType,
  Display,
  Dialog,
  DialogFlags,
  Entry,
  Label,
  MessageDialog,
  MessageType,
  ResponseType,
  Window
} = require('..')
const { collect, frame, mount, uncaught } = require('./helpers')

test('sets the title and default size', (t) => {
  const window = new Window()

  t.equal(window.visible, false, 'hidden')
  t.equal(window.title, null, 'no title')
  t.equal(window.getSurface(), null, 'no surface before it is shown')

  window.title = 'Hello'
  window.defaultWidth = 300
  window.defaultHeight = 200

  t.equal(window.title, 'Hello', 'title')
  t.equal(window.defaultWidth, 300, 'default width')
  t.equal(window.defaultHeight, 200, 'default height')
})

test('takes a child', (t) => {
  const window = new Window()
  const label = new Label(null)

  t.equal(window.child, null, 'no child')

  window.child = label

  t.ok(window.child === label, 'same wrapper')
  t.ok(label.parent === window, 'the child knows its window')

  window.child = null

  t.equal(label.parent, null, 'removed')
})

test('emits when hidden', (t) => {
  const window = new Window()

  let hides = 0

  window.on('hide', () => hides++)
  window.visible = true

  t.equal(hides, 0, 'not while shown')

  window.visible = false

  t.equal(hides, 1, 'once hidden')
})

test('draws on a surface once shown', async (t) => {
  const window = await mount(t, new Label(null))

  const surface = window.getSurface()

  t.ok(surface !== null, 'a surface')
  t.ok(window.getSurface() === surface, 'same wrapper')
  t.equal(surface.width, window.getWidth(), 'as wide as the window')
  t.equal(surface.height, window.getHeight(), 'as tall as the window')
  t.ok(surface.scaleFactor >= 1, 'a scale factor')
  t.ok(surface.display === Display.getDefault(), 'on the default display')
})

test('is drawn within its surface', async (t) => {
  const window = await mount(t, new Label(null))

  const { x, y } = window.getSurfaceTransform()

  const surface = window.getSurface()

  t.ok(x >= 0 && window.getWidth() + x <= surface.width, 'across')
  t.ok(y >= 0 && window.getHeight() + y <= surface.height, 'down')
})

test('names the X11 window it draws on', async (t) => {
  const window = await mount(t, new Label(null))

  const xid = window.getSurface().getXid()

  // GDK is only on X11 without Wayland, which the runner sees to with Xvfb.
  if (xid === null) return t.pass('GDK is not on X11')

  const display = X11.Display.open()

  t.teardown(() => display.close())

  const root = display.defaultRootWindow

  t.ok(window.getSurface().getXid() === xid, 'the same window each time')
  t.ok(display.translateCoordinates(xid, root, 0, 0) !== null, 'a window on the server')
  t.equal(display.queryPointer(xid).root, root, 'on the default screen')
})

test('is known to the application once added', (t) => {
  const application = Application.getDefault()
  const window = new Window()

  t.ok(application !== null, 'started by the runtime')
  t.ok(Application.getDefault() === application, 'same wrapper')

  application.addWindow(window)

  t.ok(application.activeWindow === window, 'the window added last')

  application.removeWindow(window)

  t.ok(application.activeWindow !== window, 'not once removed')
})

test('is on a monitor', async (t) => {
  const window = await mount(t, new Label(null))

  const monitor = Display.getDefault().getMonitorAtSurface(window.getSurface())

  t.ok(monitor !== null, 'a monitor')
  t.equal(monitor.valid, true, 'connected')
  t.ok(monitor.geometry.width > 0 && monitor.geometry.height > 0, 'has a size')
  t.ok(monitor.scaleFactor >= 1, 'a scale factor')
})

test('a timer set from a GTK callback fires on time', async (t) => {
  // The frame resolves from a GTK callback, outside the loop of the runtime.
  await frame()

  const start = Date.now()

  await new Promise((resolve) => setTimeout(resolve, 100))

  t.ok(Date.now() - start < 1000, `fired after ${Date.now() - start} ms`)
})

test('a window stays open while its answer to a close request is true', (t) => {
  const window = new Window()

  t.teardown(() => {
    window.closeRequest = null
    window.close()
  })

  let asked = 0

  window.closeRequest = () => {
    asked++

    return true
  }

  window.visible = true
  window.close()

  t.equal(asked, 1, 'asked once')
  t.equal(window.visible, true, 'and still open')

  window.closeRequest = () => false
  window.close()

  t.equal(window.visible, false, 'until it answers false')
})

test('keeps a window that nothing refers to until it is destroyed', async (t) => {
  let asked = 0
  let hides = 0

  const { ref, child } = unreferenced((window) => {
    window.closeRequest = () => {
      asked++

      return true
    }

    window.on('hide', () => hides++)
    window.visible = true
  })

  await collect(ref)

  const window = child.getNative()

  t.teardown(() => {
    window.closeRequest = null
    window.close()
  })

  window.close()

  t.equal(asked, 1, 'still answers')

  window.visible = false

  t.equal(hides, 1, 'still emits')
})

test('lets go of a destroyed window, even while it has listeners or an answer', async (t) => {
  await collect(
    destroyed((window) => {
      window.closeRequest = () => true
      window.destroy()
    })
  )

  t.pass('destroyed before it is shown')

  await collect(
    destroyed((window) => {
      window.visible = true
      window.destroy()
    })
  )

  t.pass('destroyed once shown')

  await collect(
    destroyed((window) => {
      window.visible = true
      window.close()
    })
  )

  t.pass('closed with the default answer')
})

test('lets go of a destroyed window whose child has a listener', async (t) => {
  // GTK reports to the listener of the entry while the window is disposed of,
  // which cannot happen during garbage collection.
  await collect(await focused())
  await frame()

  t.pass('collected')
})

async function focused() {
  const window = new Window()
  const entry = new Entry()

  window.child = entry
  window.visible = true

  await frame()

  entry.on('notify::hasFocus', () => {})
  entry.grabFocus()

  window.destroy()

  return new WeakRef(window)
}

test('destroys a dialog with its parent', async (t) => {
  const parent = new Window()

  parent.visible = true

  const child = new MessageDialog(
    parent,
    DialogFlags.DESTROY_WITH_PARENT,
    MessageType.INFO,
    ButtonsType.NONE,
    'Bye'
  )

  child.visible = true

  parent.destroy()

  await frame()

  t.equal(child.visible, false)
})

function destroyed(destroy) {
  const window = new Window()

  window.on('hide', () => {})

  destroy(window)

  return new WeakRef(window)
}

function unreferenced(setup) {
  const ref = new WeakRef({})

  const window = new Window()
  const child = new Label(null)

  window.child = child

  setup(window)

  return { ref, child }
}

test('closes a window whose answer throws, and reports the error', (t) => {
  const errors = uncaught(t)

  const window = new Window()
  const error = new Error('answer')

  window.closeRequest = () => {
    throw error
  }

  window.visible = true
  window.close()

  t.ok(errors.length === 1 && errors[0] === error, 'reported')
  t.equal(window.visible, false, 'closed')
})

test('closes a window whose answer is not a boolean, and reports a type error', (t) => {
  const errors = uncaught(t)

  const window = new Window()

  window.closeRequest = () => undefined
  window.visible = true
  window.close()

  t.ok(errors.length === 1 && errors[0] instanceof TypeError, 'reported')
  t.equal(window.visible, false, 'closed')
})

test('takes only a function or null as an answer', (t) => {
  const window = new Window()

  t.throws(() => {
    window.closeRequest = undefined
  }, TypeError)

  t.equal(window.closeRequest, null, 'unchanged')
})

test('reports a listener that throws, and emits again', (t) => {
  const errors = uncaught(t)

  const window = new Window()
  const error = new Error('listener')

  let hides = 0

  window.on('hide', () => {
    hides++

    throw error
  })

  for (let i = 0; i < 2; i++) {
    window.visible = true
    window.visible = false
  }

  t.equal(hides, 2, 'emitted twice')
  t.ok(errors.length === 2 && errors.every((err) => err === error), 'reported twice')
})

test('reports a listener that throws from the main loop, and emits again', async (t) => {
  const errors = uncaught(t)

  const label = new Label(null)

  await mount(t, label)

  const clock = label.getFrameClock()
  const error = new Error('listener')

  let updates = 0

  const onupdate = () => {
    updates++

    throw error
  }

  clock.on('update', onupdate).beginUpdating()

  t.teardown(() => clock.off('update', onupdate).endUpdating())

  // A listener that throws stops the others, so frames cannot be awaited.
  for (let waits = 0; updates < 2 && waits < 500; waits++) {
    await new Promise((resolve) => setTimeout(resolve, 10))
  }

  t.ok(errors.length >= 2 && errors.every((err) => err === error), 'reported each time')
})

test('emits to a listener added after removing every listener', (t) => {
  const window = new Window()

  let hides = 0

  window.on('hide', () => hides++)
  window.removeAllListeners()
  window.on('hide', () => hides++)

  window.visible = true
  window.visible = false

  t.equal(hides, 1)
})

function dialog(message) {
  return new MessageDialog(null, DialogFlags.MODAL, MessageType.INFO, ButtonsType.NONE, message)
}

test('a dialog is a window', (t) => {
  const greeting = dialog('Hello')

  t.ok(greeting instanceof Window, 'a window')

  greeting.title = 'Greeting'

  t.equal(greeting.title, 'Greeting', 'with a title')

  greeting.destroy()
})

test('constructs an empty dialog', (t) => {
  const empty = new Dialog()

  const responses = []

  empty.on('response', (response) => responses.push(response))
  empty.addButton('Done', 1)
  empty.response(1)

  t.deepStrictEqual(responses, [1])

  empty.destroy()
})

test('shows the message of a dialog as text', (t) => {
  const progress = dialog('100%s done')

  t.equal(progress.text, '100%s done', 'not as a format')

  progress.secondaryText = 'Almost'

  t.equal(progress.secondaryText, 'Almost', 'secondary text')

  progress.destroy()
})

test('emits the response of a dialog', (t) => {
  const question = dialog('Continue?')

  const responses = []

  question.on('response', (response) => responses.push(response))
  question.response(ResponseType.OK)
  question.response(3)

  t.deepStrictEqual(responses, [ResponseType.OK, 3])

  question.destroy()
})

test('answers a close request of a dialog', (t) => {
  const question = dialog('Close?')

  let asked = 0

  question.closeRequest = () => {
    asked++

    return true
  }

  question.visible = true
  question.close()

  t.equal(asked, 1, 'asked')
  t.equal(question.visible, true, 'and still open')

  question.closeRequest = null
  question.destroy()
})

test('moves the focus of a window', async (t) => {
  const entry = new Entry()

  const window = await mount(t, entry)

  t.ok(entry.root === window, 'the window is its root')

  window.focusWidget = entry

  t.ok(window.focusWidget !== null, 'focused')

  window.focusWidget = null

  t.equal(window.focusWidget, null, 'unfocused')
})
