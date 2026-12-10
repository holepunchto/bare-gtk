import GObject = require('./object')
import GTKWidget = require('./widget')

/** What a layout manager keeps about one child, as a `GtkLayoutChild`. */
interface GTKLayoutChild extends GObject {
  /** The widget this is about, or `null` once the widget is gone. */
  readonly childWidget: GTKWidget | null
}

declare class GTKLayoutChild {
  protected constructor()
}

export = GTKLayoutChild
