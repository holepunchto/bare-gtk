const binding = require('../binding')
const wrap = require('./wrap')
const GObject = require('./object')

module.exports = exports = class GTKSettings extends GObject {
  static _events = {
    'notify::applicationPreferDarkTheme':
      binding.SETTINGS_EVENT_NOTIFY_APPLICATION_PREFER_DARK_THEME,
    'notify::xftDpi': binding.SETTINGS_EVENT_NOTIFY_XFT_DPI
  }

  static getDefault() {
    return wrap(GTKSettings, binding.settingsGetDefault())
  }

  get applicationPreferDarkTheme() {
    return binding.settingsApplicationPreferDarkTheme(this._tag)
  }

  set applicationPreferDarkTheme(value) {
    binding.settingsApplicationPreferDarkTheme(this._tag, value)
  }

  get xftDpi() {
    return binding.settingsXftDpi(this._tag)
  }

  set xftDpi(value) {
    binding.settingsXftDpi(this._tag, value)
  }
}

wrap.register('GtkSettings', exports)
