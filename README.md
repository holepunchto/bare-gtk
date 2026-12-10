# bare-gtk

GTK 4 for Bare on Linux. It gives you GTK widgets in JavaScript, along with a runtime that starts GTK for you, so a Bare app can have a native Linux window.

```
npm i bare-gtk
```

## Usage

```js
const { Application, Window, Label, GestureClick } = require('bare-gtk')

const window = new Window()

window.title = 'Hello'
window.defaultWidth = 400
window.defaultHeight = 300

Application.getDefault().addWindow(window)

const label = new Label('Click me')

const click = new GestureClick()

label.addController(click)

let clicks = 0

click.on('pressed', () => {
  label.label = `Clicked ${++clicks} times`
})

window.child = label
window.visible = true
```

Build the app with `bare-build` and this runtime. GTK needs an application ID, which `--identifier` sets:

```console
bare-build --host linux-x64 --runtime bare-gtk/runtime --identifier com.example.Hello index.js
```

Objects that have events, such as windows, entries and gestures, emit them as ordinary events. GTK is only asked to report an event while something listens to it.

## License

Apache-2.0
