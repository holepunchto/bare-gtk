import GTKWidget = require('./widget')
import GTKAdjustment = require('./adjustment')

/** A widget that scrolls its child, as a `GtkScrolledWindow`. */
interface GTKScrolledWindow extends GTKWidget {
  child: GTKWidget | null

  /**
   * What horizontal scrolling moves. Read and set its `value` to scroll. Set it to `null` for a new
   * one.
   */
  get hadjustment(): GTKAdjustment
  set hadjustment(adjustment: GTKAdjustment | null)

  /**
   * What vertical scrolling moves. Read and set its `value` to scroll. Set it to `null` for a new
   * one.
   */
  get vadjustment(): GTKAdjustment
  set vadjustment(adjustment: GTKAdjustment | null)

  /** When the horizontal scroll bar is shown, as a `PolicyType` value. */
  hscrollbarPolicy: number

  /** When the vertical scroll bar is shown, as a `PolicyType` value. */
  vscrollbarPolicy: number
}

declare class GTKScrolledWindow {
  constructor()
}

export = GTKScrolledWindow
