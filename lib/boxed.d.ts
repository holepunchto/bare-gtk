import { tag, handle, Handle } from 'bare-gobject-registry'

/** The base of every boxed type in this module that is not a plain struct. */
interface GBoxed {
  readonly [tag]: number

  readonly [handle]: Handle
}

declare class GBoxed {
  protected constructor()
}

export = GBoxed
