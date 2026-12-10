import GTKWidget = require('./widget')

/**
 * A single line of editable text, as a `GtkEntry`. The focus goes to the text inside the entry
 * rather than the entry itself, so follow it with a `GTKEventControllerFocus`.
 */
interface GTKEntry extends GTKWidget<GTKEntry.Events> {
  text: string

  /** Whether the user can change the text. */
  editable: boolean

  /** Where the caret is, as a character offset. */
  readonly cursorPosition: number

  /** Move the caret to `position`, a character offset. -1 means the end of the text. */
  setPosition(position: number): this

  /**
   * The selected range, as character offsets, with whether it is not empty as `result`. When
   * nothing is selected, both offsets are the caret.
   */
  getSelectionBounds(): { result: boolean; startPos: number; endPos: number }

  /** Select the characters from `start` to `end`. -1 means the end of the text. */
  selectRegion(start: number, end: number): this

  /** Take the keyboard focus without selecting all the text, as `grabFocus()` does. */
  grabFocusWithoutSelecting(): boolean

  /** Text shown while the entry is empty, or `null`. */
  placeholderText: string | null

  /** Whether the text is shown. Set it to `false` for a password. */
  visibility: boolean

  /** What the text is for, as an `InputPurpose` value. */
  inputPurpose: number

  /** Hints for input methods, as `InputHints` values combined with `|`. */
  inputHints: number

  /** Where the text sits when it is shorter than the entry, from 0 (start) to 1 (end). */
  xalign: number
}

declare class GTKEntry {
  constructor()
}

declare namespace GTKEntry {
  export interface Events extends GTKWidget.Events {
    /** The text changed. */
    changed: []

    /** The caret moved. */
    'notify::cursorPosition': []

    /**
     * `text` is about to be inserted at `position`, a character offset. `length` is its length in
     * bytes.
     */
    insertText: [text: string, length: number, position: number]

    /** The characters from `start` to `end` are about to be deleted. -1 means the end of the text. */
    deleteText: [start: number, end: number]

    /** The user pressed Enter. */
    activate: []
  }
}

export = GTKEntry
