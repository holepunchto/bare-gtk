# Conventions

Each API maps to one GTK, GDK, GLib, Gio or Pango API, under the same name, and does not combine calls or invent names. This document describes how those APIs are translated to JavaScript, and lists the few parts that have no API to map to.

GObject Introspection describes how GTK maps to languages other than C, and GJS and PyGObject follow it. Where this document gives no rule of its own, such as for which arguments are nullable or what an array argument holds, the introspection data decides.

## Classes

A class keeps its name without the library prefix, so `GtkWindow` is `Window`, `GdkCursor` is `Cursor` and `PangoLayout` is `Layout`. Where two libraries have a type of the same name, the one from GTK drops its prefix and the other keeps it, so `PangoWrapMode` keeps its name next to `GtkWrapMode`. The declarations of a class name it after its library, such as `GTKWindow`, `GDKCursor` and `PangoLayout`.

```js
const { Application, Window } = require('bare-gtk')
```

An object lives as long as its wrapper, or as long as GTK holds it, so nothing that counts references is exposed. There is no `ref`, `unref` or `ref_sink`. An object has one wrapper, so reading the same object twice gives the same wrapper. It is wrapped as the most specific class that this module binds, going by its GType, so a `GtkLabel` read through `get_first_child()`, which returns a `GtkWidget`, is a `Label`. Handing an object to GTK, such as adding a child, does not keep its wrapper. GTK keeps the object, and reading it back after the wrapper is gone gives a new wrapper of the most specific class bound to its GType. A `FrameFixed` has no GType of its own, so it reads back as a `Fixed`. A window keeps its wrapper from creation until it is destroyed, as GTK keeps the window until then, so its listeners and answers last as long as it does. Once it is destroyed, GTK reports nothing more for it, so it lets go of its wrapper even while listeners remain. Any other object keeps its wrapper while the wrapper has a listener or an answer, so an object that GTK holds, such as the default settings, keeps reporting its signals without you holding on to it. The wrapper keeps the object alive until its last listener and answer are removed, even once GTK no longer holds it, so remove them when you are done with an object.

## Constructors

The `new` function of a class, such as `gtk_window_new()`, is its constructor, and takes the same arguments in the same order.

```js
// gtk_window_new()
const window = new Window()

// gtk_message_dialog_new()
new MessageDialog(window, DialogFlags.MODAL, MessageType.INFO, ButtonsType.OK, 'Saved')
```

Any other constructor, such as `gdk_cursor_new_from_name()`, is a static method named after the rest of the function name in camel case, which returns a new instance.

```js
// gdk_cursor_new_from_name()
const cursor = Cursor.newFromName('pointer', null)
```

A class that GTK does not let you construct, such as `GtkWidget`, or whose instance GTK hands out, such as `GdkDisplay`, throws a `TypeError` when constructed. Its instance comes from the function that gives it. The runtime makes the one application, so `Application` throws too, and the application comes from `Application.getDefault()`.

```js
// gtk_application_get_default()
const application = Application.getDefault()
```

## Properties

A GObject property is a JavaScript property, named in camel case: `cursor-position` is `cursorPosition`. The `gtk-` prefix of a setting is dropped, as the class already says it is GTK's, so `gtk-application-prefer-dark-theme` is `applicationPreferDarkTheme`.

```js
window.title = 'Hello'
window.defaultWidth = 400
```

A getter and a setter for a value that is not a GObject property, such as `pango_layout_get_width()` and `pango_layout_set_width()`, are a JavaScript property too, named after the value. A getter that has no setter is a method like any other function, so `gtk_widget_get_first_child()` is `widget.getFirstChild()`. Where a GObject property holds the value, the property is used, so `gtk_widget_set_size_request()` is the `widthRequest` and `heightRequest` properties.

A property that GTK only reads is only read.

## Methods

A function that takes the object as its first argument is a method, named in camel case without the type prefix: `gtk_application_hold()` is `application.hold()`. A function of the type that does not take an object of it, such as `gtk_style_context_add_provider_for_display()`, is a static method named the same way.

```js
application.hold().release()

StyleContext.addProviderForDisplay(display, provider, STYLE_PROVIDER_PRIORITY_APPLICATION)
```

The other arguments keep their order. An argument that only gives the length of another, such as the length of the text passed to `pango_layout_set_markup()`, is left out, as JavaScript knows the length. Every other argument must be given, as C has no overloads. Where GTK takes `NULL`, the argument takes `null`. Only `null` stands for `NULL`, so `undefined` throws.

```js
// pango_layout_set_markup(layout, markup, length)
layout.setMarkup('<b>Hello</b>')

// gtk_widget_insert_after(widget, parent, previous_sibling)
child.insertAfter(parent, null)
```

A struct argument is flattened into its fields, unless that is ambiguous.

A function that returns nothing returns the object it was called on, so calls can be chained.

A function with out parameters returns an object keyed by their names, with what the function returns, if anything, as `result`. Where the return value only says whether the out parameters were filled, the object holds the out parameters alone, and the method returns `null` instead when they were not.

```js
// pango_layout_get_pixel_size(layout, &width, &height)
const { width, height } = layout.getPixelSize()

// gtk_widget_compute_bounds(widget, target, &bounds)
const bounds = widget.computeBounds(target) // { x, y, width, height } or null
```

An argument of the wrong type throws a `TypeError` before GTK is called. That includes an object of the wrong class, and `null` where GTK does not take `NULL`.

A function that fails with a `GError` throws an `Error` with the message, `code` and `domain` of the error.

```js
// gdk_texture_new_from_filename()
Texture.newFromFilename('/missing.png') // throws
```

## Async calls

A function that ends in `_async`, and the `_finish` function that goes with it, are one method under the name of the first. It takes the arguments of the `_async` function except the callback and its data, and returns a promise. The promise resolves with what `_finish` returns, and rejects with its `GError` as an `Error`. A `GCancellable` is a `Cancellable`, or `null`, in its place.

```js
// gdk_clipboard_read_text_async() and gdk_clipboard_read_text_finish()
const cancellable = new Cancellable()

const text = await clipboard.readTextAsync(cancellable)
```

## Signals

A signal that returns nothing becomes an event, named in camel case: `value-changed` is `valueChanged`. An event passes every argument of the signal except the object that emits it, as that is the object the listener is on. A signal is an event of the class that declares it, so every subclass has it too.

```js
click.on('pressed', (presses, x, y) => {})
```

A detailed signal is an event for each detail, named after the signal and the detail. The detail of `notify` is the name of a property, so it is in camel case as the property is.

```js
// notify::cursor-position
entry.on('notify::cursorPosition', () => {})
```

GTK is only asked to report a signal while something listens to it.

A listener that throws is reported as an uncaught exception, which Bare's `uncaughtException` event can catch.

## Answers

A signal whose return value is an answer, such as whether to stop a window from closing, becomes a property that holds a function, under the same name as an event would have. The function receives the arguments of the signal, as an event would, and returns the answer. While the property is `null`, the signal is not connected, so GTK's own answer applies.

```js
// close-request
window.closeRequest = () => true
```

An answer is not an event, as only one function can give it.

An answer that throws, or that returns a value of the wrong type, cannot throw back into GTK. Its error is reported as an uncaught exception, which Bare's `uncaughtException` event can catch, and GTK's own answer applies.

## Values

A string is a JavaScript string, and `NULL` is `null`, both ways. GTK takes a string as a C string, which ends at its first NUL, so a string that holds a NUL throws a `TypeError`. A list or an array of values is an array.

A struct that is returned, or that a property holds, is a plain object with the names of its fields, so a `GdkRectangle` is `{ x, y, width, height }`. A struct that holds other structs is flattened into the fields of those, so a `graphene_rect_t` is `{ x, y, width, height }` too. Every field must be given, as GTK has no partial struct.

A boxed type that is not a plain struct, such as `GdkContentFormats` or `PangoFontDescription`, is a class like any other, and its functions are its methods.

```js
const types = clipboard.formats.getMimeTypes()
```

Sizes are in logical pixels, as in GTK. Pango sizes are in Pango units, of which there are `SCALE` to a pixel.

```js
layout.width = 200 * SCALE
```

A name keeps the casing that the introspection data gives it, so an acronym is cased as a word: `get_mime_types` is `getMimeTypes`.

## Constants

The values of an enum or a set of flags are grouped under the name of its type, as a class is named, and exported by the module. A value is named as the introspection data names it, which is its C name without the prefix of the type, in upper case. So `GTK_ORIENTATION_HORIZONTAL` is `Orientation.HORIZONTAL`, and `GTK_INPUT_HINT_NO_SPELLCHECK` is `InputHints.NO_SPELLCHECK`.

```js
const { InputHints, Orientation } = require('bare-gtk')

entry.inputHints = InputHints.SPELLCHECK | InputHints.EMOJI
```

A constant that belongs to no enum, such as `PANGO_SCALE`, is exported by the module under its name without the library prefix, as `SCALE`.

## Divergences

GTK 4 has no signal for when the size of a widget changes, and its own layout managers size a child from what the child prefers. So this module adds three types of its own, which use the `Bare` prefix in their declarations:

- `FrameFixed` is a `Fixed` whose layout manager is a `FrameLayout`.
- `FrameLayout` is a layout manager that places each child at an exact frame, and emits `resize` with the width and height it lays out at.
- `FrameLayoutChild` holds the `frame` of one child, as `{ x, y, width, height }`, and its `transform`, as sixteen numbers in the order CSS uses for `matrix3d()`.

```js
const fixed = new FrameFixed()

fixed.layoutManager.on('resize', (width, height) => {
  fixed.layoutManager.getLayoutChild(child).frame = { x: 0, y: 0, width, height }
})
```
