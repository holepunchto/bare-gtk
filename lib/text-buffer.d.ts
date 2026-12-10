import GObject = require('./object')

/** The text of a `GTKTextView`, as a `GtkTextBuffer`. Positions are character offsets. */
interface GTKTextBuffer extends GObject<GTKTextBuffer.Events> {
  text: string

  /** Where the caret is. */
  readonly cursorPosition: number

  /**
   * The selected range, with whether it is not empty as `result`. When nothing is selected, both
   * offsets are the caret.
   */
  getSelectionBounds(): { result: boolean; start: number; end: number }

  /** Select the characters between `ins`, where the caret goes, and `bound`. */
  selectRange(ins: number, bound: number): this
}

declare class GTKTextBuffer {
  /** Create an empty buffer. `table` holds the tags of its text, and must be `null` for a new one. */
  constructor(table: null)
}

declare namespace GTKTextBuffer {
  export interface Events {
    /** The text changed. */
    changed: []

    /** The caret moved. */
    'notify::cursorPosition': []

    /** `text` is about to be inserted at `location`. `len` is its length in bytes. */
    insertText: [location: number, text: string, len: number]

    /** The text from `start` to `end` is about to be deleted. */
    deleteRange: [start: number, end: number]
  }
}

export = GTKTextBuffer
