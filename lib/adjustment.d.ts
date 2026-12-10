import GObject = require('./object')

/** A value within a range, as a `GtkAdjustment`. Scrolled windows scroll by moving one. */
interface GTKAdjustment extends GObject<GTKAdjustment.Events> {
  value: number

  /** The largest value. */
  upper: number
}

declare class GTKAdjustment {
  constructor(
    value: number,
    lower: number,
    upper: number,
    stepIncrement: number,
    pageIncrement: number,
    pageSize: number
  )
}

declare namespace GTKAdjustment {
  export interface Events {
    valueChanged: []
  }
}

export = GTKAdjustment
