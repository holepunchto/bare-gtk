import GTKLayoutChild = require('./layout-child')

/** The frame of one child of a `BareFrameLayout`. */
interface BareFrameLayoutChild extends GTKLayoutChild {
  /** Where the child is placed. */
  frame: { x: number; y: number; width: number; height: number }

  /**
   * A 3D transform for the child, as sixteen numbers in the order CSS uses for `matrix3d()`, or
   * `null` for none.
   */
  transform: number[] | null
}

declare class BareFrameLayoutChild {
  protected constructor()
}

export = BareFrameLayoutChild
