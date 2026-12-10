import GObject = require('./object')
import GTKLayoutChild = require('./layout-child')
import GTKWidget = require('./widget')

/** Places the children of a widget, as a `GtkLayoutManager`. */
interface GTKLayoutManager<M extends Record<keyof M, unknown[]> = {}> extends GObject<M> {
  /**
   * What the manager keeps about `widget`. Throws an `Error` if `widget` is not
   * a child of the widget of the manager, or if the manager keeps nothing about
   * its children.
   */
  getLayoutChild(widget: GTKWidget): GTKLayoutChild
}

declare class GTKLayoutManager<M extends Record<keyof M, unknown[]> = {}> {
  protected constructor()
}

export = GTKLayoutManager
