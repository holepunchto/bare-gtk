const Application = require('./lib/application')

// A test case closing its window must not take the app down with it, and GTK
// quits an application once it has no windows unless something holds it.
Application.getDefault().hold()
