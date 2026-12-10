export const Orientation: { readonly HORIZONTAL: number; readonly VERTICAL: number }

export const Overflow: { readonly VISIBLE: number; readonly HIDDEN: number }

export const Justification: {
  readonly LEFT: number
  readonly RIGHT: number
  readonly CENTER: number
  readonly FILL: number
}

export const WrapMode: {
  readonly NONE: number
  readonly CHAR: number
  readonly WORD: number
  readonly WORD_CHAR: number
}

export const PangoWrapMode: {
  readonly WORD: number
  readonly CHAR: number
  readonly WORD_CHAR: number
}

export const EllipsizeMode: {
  readonly NONE: number
  readonly START: number
  readonly MIDDLE: number
  readonly END: number
}

export const PropagationPhase: {
  readonly NONE: number
  readonly CAPTURE: number
  readonly BUBBLE: number
  readonly TARGET: number
}

export const EventSequenceState: {
  readonly NONE: number
  readonly CLAIMED: number
  readonly DENIED: number
}

export const InputSource: {
  readonly MOUSE: number
  readonly PEN: number
  readonly KEYBOARD: number
  readonly TOUCHSCREEN: number
  readonly TOUCHPAD: number
  readonly TRACKPOINT: number
  readonly TABLET_PAD: number
}

export const PolicyType: {
  readonly ALWAYS: number
  readonly AUTOMATIC: number
  readonly NEVER: number
  readonly EXTERNAL: number
}

export const ScrollablePolicy: { readonly MINIMUM: number; readonly NATURAL: number }

export const ResponseType: {
  readonly NONE: number
  readonly REJECT: number
  readonly ACCEPT: number
  readonly DELETE_EVENT: number
  readonly OK: number
  readonly CANCEL: number
  readonly CLOSE: number
  readonly YES: number
  readonly NO: number
  readonly APPLY: number
  readonly HELP: number
}

export const MessageType: {
  readonly INFO: number
  readonly WARNING: number
  readonly QUESTION: number
  readonly ERROR: number
  readonly OTHER: number
}

export const ButtonsType: {
  readonly NONE: number
  readonly OK: number
  readonly CLOSE: number
  readonly CANCEL: number
  readonly YES_NO: number
  readonly OK_CANCEL: number
}

export const DialogFlags: {
  readonly MODAL: number
  readonly DESTROY_WITH_PARENT: number
  readonly USE_HEADER_BAR: number
}

export const InputPurpose: {
  readonly FREE_FORM: number
  readonly ALPHA: number
  readonly DIGITS: number
  readonly NUMBER: number
  readonly PHONE: number
  readonly URL: number
  readonly EMAIL: number
  readonly NAME: number
  readonly PASSWORD: number
  readonly PIN: number
  readonly TERMINAL: number
}

export const InputHints: {
  readonly NONE: number
  readonly SPELLCHECK: number
  readonly NO_SPELLCHECK: number
  readonly WORD_COMPLETION: number
  readonly LOWERCASE: number
  readonly UPPERCASE_CHARS: number
  readonly UPPERCASE_WORDS: number
  readonly UPPERCASE_SENTENCES: number
  readonly INHIBIT_OSK: number
  readonly VERTICAL_WRITING: number
  readonly EMOJI: number
  readonly NO_EMOJI: number

  /** Only with GTK 4.14 and later. */
  readonly PRIVATE?: number
}

export const STYLE_PROVIDER_PRIORITY_FALLBACK: number
export const STYLE_PROVIDER_PRIORITY_THEME: number
export const STYLE_PROVIDER_PRIORITY_SETTINGS: number
export const STYLE_PROVIDER_PRIORITY_APPLICATION: number
export const STYLE_PROVIDER_PRIORITY_USER: number

/** The number of Pango units in a pixel. */
export const SCALE: number
