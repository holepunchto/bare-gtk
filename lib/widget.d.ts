import GObject = require('./object')
import GDKCursor = require('./cursor')
import GDKFrameClock = require('./frame-clock')
import PangoContext = require('./context')
import GTKEventController = require('./event-controller')
import GTKLayoutManager = require('./layout-manager')
import GTKWindow = require('./window')

/** The base of every widget, as a `GtkWidget`. */
interface GTKWidget<M extends Record<keyof M, unknown[]> = GTKWidget.Events> extends GObject<M> {
  /** Whether the widget is shown. */
  visible: boolean

  /** How opaque the widget is, from 0 to 1. */
  opacity: number

  /** Whether content that does not fit is shown or clipped, as an `Overflow` value. */
  overflow: number

  /** The smallest width the widget asks for. -1 means no request. */
  widthRequest: number

  /** The smallest height the widget asks for. -1 means no request. */
  heightRequest: number

  /** How many device pixels the widget has per logical pixel. */
  readonly scaleFactor: number

  /** The window the widget is in, or `null`. */
  readonly root: GTKWindow | null

  /** Whether the widget has the keyboard focus. */
  readonly hasFocus: boolean

  readonly parent: GTKWidget | null

  /**
   * What places the children of the widget, or `null` for the default of its type. Setting a layout
   * manager that a widget already uses throws an `Error`.
   */
  layoutManager: GTKLayoutManager | null

  /** Whether the widget can be the target of pointer events. */
  canTarget: boolean

  /** The cursor shown over the widget, or `null` for the cursor of its parent. */
  cursor: GDKCursor | null

  /** Whether the widget responds to input. */
  sensitive: boolean

  /** The nearest widget above this one with a surface of its own, such as a window, or `null`. */
  getNative(): GTKWidget | null

  getFirstChild(): GTKWidget | null

  getLastChild(): GTKWidget | null

  getNextSibling(): GTKWidget | null

  getPrevSibling(): GTKWidget | null

  /** The width the widget was given in the last layout. */
  getWidth(): number

  /** The height the widget was given in the last layout. */
  getHeight(): number

  /** The clock the widget draws by, or `null` before it is realized. */
  getFrameClock(): GDKFrameClock | null

  /** Move the keyboard focus to the widget. Returns whether it took it. */
  grabFocus(): boolean

  addCssClass(name: string): this

  removeCssClass(name: string): this

  hasCssClass(name: string): boolean

  /** The Pango context the widget lays out its text with. */
  getPangoContext(): PangoContext

  /** Show the cursor called `name`, such as `'pointer'` or `'text'`, or the cursor of the parent for `null`. */
  setCursorFromName(name: string | null): this

  /**
   * Ask how big the widget wants to be along `orientation`, an `Orientation` value, given
   * `forSize` along the other axis. -1 means any size.
   */
  measure(
    orientation: number,
    forSize: number
  ): { minimum: number; natural: number; minimumBaseline: number; naturalBaseline: number }

  /** The bounds of the widget in the coordinates of `target`, or `null` if they are unrelated. */
  computeBounds(target: GTKWidget): { x: number; y: number; width: number; height: number } | null

  /** The point `x`, `y` of the widget in the coordinates of `target`, or `null` if they are unrelated. */
  computePoint(target: GTKWidget, x: number, y: number): { x: number; y: number } | null

  /** Add the widget to `parent`, after `previousSibling`, or first when that is `null`. */
  insertAfter(parent: GTKWidget, previousSibling: GTKWidget | null): this

  /** Add the widget to `parent`, before `nextSibling`, or last when that is `null`. */
  insertBefore(parent: GTKWidget, nextSibling: GTKWidget | null): this

  /**
   * Add a controller that reports input on the widget.
   * @throws An `Error` when `controller` is already added to a widget.
   */
  addController(controller: GTKEventController<any>): this

  /**
   * Remove a controller added with `addController()`.
   * @throws An `Error` when `controller` is not added to this widget.
   */
  removeController(controller: GTKEventController<any>): this

  /** Remove the widget from its parent. */
  unparent(): this
}

declare class GTKWidget<M extends Record<keyof M, unknown[]> = GTKWidget.Events> {
  protected constructor()
}

declare namespace GTKWidget {
  export interface Events {
    /** The widget was hidden, such as by setting `visible`. */
    hide: []

    /** `scaleFactor` changed, for example because the window moved to another monitor. */
    'notify::scaleFactor': []

    /** `hasFocus` changed. */
    'notify::hasFocus': []
  }
}

export = GTKWidget
