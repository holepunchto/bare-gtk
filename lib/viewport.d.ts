import GTKWidget = require('./widget')
import GTKAdjustment = require('./adjustment')

/** Lets a widget that cannot scroll by itself be put in a `GTKScrolledWindow`, as a `GtkViewport`. */
interface GTKViewport extends GTKWidget {
  child: GTKWidget | null

  /**
   * Whether the child gets its minimum width or the width it asks for, as a `ScrollablePolicy` value.
   */
  hscrollPolicy: number

  /**
   * Whether the child gets its minimum height or the height it asks for, as a `ScrollablePolicy` value.
   */
  vscrollPolicy: number
}

declare class GTKViewport {
  /** Create a viewport that scrolls by the adjustments given, or by its own where they are `null`. */
  constructor(hadjustment: GTKAdjustment | null, vadjustment: GTKAdjustment | null)
}

export = GTKViewport
