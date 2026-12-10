#include <assert.h>
#include <bare.h>
#include <js.h>
#include <utf.h>

#include <gtk/gtk.h>

#include "lib/bridging.h"
#include "lib/cancellable.h"
#include "lib/constants.h"
#include "lib/content-formats.h"
#include "lib/context.h"
#include "lib/css-provider.h"
#include "lib/cursor.h"
#include "lib/clipboard.h"
#include "lib/display.h"
#include "lib/message-dialog.h"
#include "lib/monitor.h"
#include "lib/native.h"
#include "lib/surface.h"
#include "lib/fixed.h"
#include "lib/font-description.h"
#include "lib/frame-layout.h"
#include "lib/editable.h"
#include "lib/entry.h"
#include "lib/spinner.h"
#include "lib/switch.h"
#include "lib/text-buffer.h"
#include "lib/text-view.h"
#include "lib/label.h"
#include "lib/layout.h"
#include "lib/layout-child.h"
#include "lib/layout-manager.h"
#include "lib/picture.h"
#include "lib/style-context.h"
#include "lib/texture.h"
#include "lib/adjustment.h"
#include "lib/device.h"
#include "lib/event-controller-focus.h"
#include "lib/event-controller-motion.h"
#include "lib/event-controller.h"
#include "lib/gesture-click.h"
#include "lib/gesture-drag.h"
#include "lib/gesture.h"
#include "lib/application.h"
#include "lib/frame-clock.h"
#include "lib/settings.h"
#include "lib/scrolled-window.h"
#include "lib/viewport.h"
#include "lib/widget.h"
#include "lib/window.h"
#include "lib/object.h"

static js_value_t *
bare_gtk_exports(js_env_t *env, js_value_t *exports) {
  int err;

  bare_gtk_state_t *state = bare_gtk_state_create(env, exports);

#define V(name, fn) \
  { \
    js_value_t *val; \
    err = js_create_function(env, name, -1, fn, state, &val); \
    assert(err == 0); \
    err = js_set_named_property(env, exports, name, val); \
    assert(err == 0); \
  }

  // The registry's own functions take the registry, not the state around it.
#define R(name, fn) \
  { \
    js_value_t *val; \
    err = js_create_function(env, name, -1, fn, state->registry, &val); \
    assert(err == 0); \
    err = js_set_named_property(env, exports, name, val); \
    assert(err == 0); \
  }

  R("claim", bare_gobject_claim)
  R("wrapper", bare_gobject_wrapper)
  R("registrySize", bare_gobject_registry_size)
  R("handle", bare_gobject_handle)
  R("adopt", bare_gobject_adopt)

  V("objectEventMask", bare_gtk_object_event_mask)
  V("objectTypeNames", bare_gtk_object_type_names)

  V("widgetVisible", bare_gtk_widget_visible)
  V("widgetWidthRequest", bare_gtk_widget_width_request)
  V("widgetHeightRequest", bare_gtk_widget_height_request)
  V("widgetRoot", bare_gtk_widget_root)
  V("widgetHasFocus", bare_gtk_widget_has_focus)
  V("rootFocus", bare_gtk_root_focus)
  V("widgetGetFrameClock", bare_gtk_widget_get_frame_clock)
  V("widgetGetPangoContext", bare_gtk_widget_get_pango_context)
  V("widgetOpacity", bare_gtk_widget_opacity)
  V("widgetOverflow", bare_gtk_widget_overflow)
  V("widgetParent", bare_gtk_widget_parent)
  V("widgetInsertAfter", bare_gtk_widget_insert_after)
  V("widgetInsertBefore", bare_gtk_widget_insert_before)
  V("widgetUnparent", bare_gtk_widget_unparent)
  V("widgetAddController", bare_gtk_widget_add_controller)
  V("widgetRemoveController", bare_gtk_widget_remove_controller)

  V("eventControllerPropagationPhase", bare_gtk_event_controller_propagation_phase)
  V("eventControllerGetCurrentEventDevice", bare_gtk_event_controller_get_current_event_device)
  V("eventControllerReset", bare_gtk_event_controller_reset)
  V("eventControllerFocusInit", bare_gtk_event_controller_focus_init)
  V("eventControllerMotionInit", bare_gtk_event_controller_motion_init)

  V("gestureSetState", bare_gtk_gesture_set_state)
  V("gestureSingleButton", bare_gtk_gesture_single_button)
  V("gestureClickInit", bare_gtk_gesture_click_init)
  V("gestureDragInit", bare_gtk_gesture_drag_init)
  V("gestureDragGetStartPoint", bare_gtk_gesture_drag_get_start_point)
  V("gestureDragGetOffset", bare_gtk_gesture_drag_get_offset)

  V("deviceSource", bare_gtk_device_source)

  V("adjustmentInit", bare_gtk_adjustment_init)
  V("adjustmentValue", bare_gtk_adjustment_value)
  V("adjustmentUpper", bare_gtk_adjustment_upper)

  V("scrolledWindowInit", bare_gtk_scrolled_window_init)
  V("scrolledWindowChild", bare_gtk_scrolled_window_child)
  V("scrolledWindowPolicy", bare_gtk_scrolled_window_policy)
  V("scrolledWindowAdjustment", bare_gtk_scrolled_window_adjustment)

  V("viewportInit", bare_gtk_viewport_init)
  V("viewportChild", bare_gtk_viewport_child)
  V("viewportHscrollPolicy", bare_gtk_viewport_hscroll_policy)
  V("viewportVscrollPolicy", bare_gtk_viewport_vscroll_policy)
  V("widgetGetFirstChild", bare_gtk_widget_get_first_child)
  V("widgetGetLastChild", bare_gtk_widget_get_last_child)
  V("widgetGetNextSibling", bare_gtk_widget_get_next_sibling)
  V("widgetGetPrevSibling", bare_gtk_widget_get_prev_sibling)
  V("widgetGetWidth", bare_gtk_widget_get_width)
  V("widgetGetHeight", bare_gtk_widget_get_height)
  V("widgetScaleFactor", bare_gtk_widget_scale_factor)
  V("widgetGetNative", bare_gtk_widget_get_native)
  V("widgetComputeBounds", bare_gtk_widget_compute_bounds)
  V("widgetComputePoint", bare_gtk_widget_compute_point)
  V("widgetMeasure", bare_gtk_widget_measure)
  V("widgetAddCssClass", bare_gtk_widget_add_css_class)
  V("widgetRemoveCssClass", bare_gtk_widget_remove_css_class)
  V("widgetHasCssClass", bare_gtk_widget_has_css_class)

  V("widgetLayoutManager", bare_gtk_widget_layout_manager)

  V("fixedInit", bare_gtk_fixed_init)

  V("layoutManagerLayoutChild", bare_gtk_layout_manager_layout_child)

  V("layoutChildChildWidget", bare_gtk_layout_child_child_widget)

  V("frameLayoutInit", bare_gtk_frame_layout_init)
  V("frameLayoutEventMask", bare_gtk_frame_layout_event_mask)
  V("frameLayoutChildFrame", bare_gtk_frame_layout_child_frame)
  V("frameLayoutChildTransform", bare_gtk_frame_layout_child_transform)

  V("textureNewFromFilename", bare_gtk_texture_new_from_filename)
  V("textureWidth", bare_gtk_texture_width)
  V("textureHeight", bare_gtk_texture_height)

  V("pictureInit", bare_gtk_picture_init)
  V("picturePaintable", bare_gtk_picture_paintable)
  V("pictureKeepAspectRatio", bare_gtk_picture_keep_aspect_ratio)
  V("pictureCanShrink", bare_gtk_picture_can_shrink)

  V("widgetGrabFocus", bare_gtk_widget_grab_focus)

  V("widgetCanTarget", bare_gtk_widget_can_target)
  V("widgetCursor", bare_gtk_widget_cursor)
  V("widgetSetCursorFromName", bare_gtk_widget_set_cursor_from_name)

  V("cursorNewFromName", bare_gtk_cursor_new_from_name)
  V("cursorNewFromTexture", bare_gtk_cursor_new_from_texture)
  V("cursorName", bare_gtk_cursor_name)
  V("cursorFallback", bare_gtk_cursor_fallback)
  V("cursorTexture", bare_gtk_cursor_texture)
  V("cursorHotspotX", bare_gtk_cursor_hotspot_x)
  V("cursorHotspotY", bare_gtk_cursor_hotspot_y)
  V("widgetSensitive", bare_gtk_widget_sensitive)

  V("spinnerInit", bare_gtk_spinner_init)
  V("spinnerSpinning", bare_gtk_spinner_spinning)

  V("switchInit", bare_gtk_switch_init)
  V("switchActive", bare_gtk_switch_active)

  V("entryInit", bare_gtk_entry_init)
  V("entryGrabFocusWithoutSelecting", bare_gtk_entry_grab_focus_without_selecting)
  V("entryPlaceholderText", bare_gtk_entry_placeholder_text)
  V("entryVisibility", bare_gtk_entry_visibility)
  V("entryInputPurpose", bare_gtk_entry_input_purpose)
  V("entryInputHints", bare_gtk_entry_input_hints)

  V("editableText", bare_gtk_editable_text)
  V("editableEditable", bare_gtk_editable_editable)
  V("editableGetSelectionBounds", bare_gtk_editable_get_selection_bounds)
  V("editableXalign", bare_gtk_editable_xalign)
  V("editablePosition", bare_gtk_editable_position)
  V("editableSelectRegion", bare_gtk_editable_select_region)

  V("textViewInit", bare_gtk_text_view_init)
  V("textViewJustification", bare_gtk_text_view_justification)
  V("textViewBuffer", bare_gtk_text_view_buffer)
  V("textViewEditable", bare_gtk_text_view_editable)
  V("textViewWrapMode", bare_gtk_text_view_wrap_mode)
  V("textViewInputPurpose", bare_gtk_text_view_input_purpose)
  V("textViewInputHints", bare_gtk_text_view_input_hints)

  V("textBufferInit", bare_gtk_text_buffer_init)
  V("textBufferText", bare_gtk_text_buffer_text)
  V("textBufferGetSelectionBounds", bare_gtk_text_buffer_get_selection_bounds)
  V("textBufferCursorPosition", bare_gtk_text_buffer_cursor_position)
  V("textBufferSelectRange", bare_gtk_text_buffer_select_range)

  V("labelInit", bare_gtk_label_init)
  V("labelLabel", bare_gtk_label_label)
  V("labelSetMarkup", bare_gtk_label_set_markup)
  V("labelWrap", bare_gtk_label_wrap)
  V("labelWrapMode", bare_gtk_label_wrap_mode)
  V("labelLines", bare_gtk_label_lines)
  V("labelEllipsize", bare_gtk_label_ellipsize)
  V("labelXalign", bare_gtk_label_xalign)
  V("labelYalign", bare_gtk_label_yalign)
  V("labelJustify", bare_gtk_label_justify)

  V("cssProviderInit", bare_gtk_css_provider_init)
  V("cssProviderLoadFromData", bare_gtk_css_provider_load_from_data)

  V("displayGetDefault", bare_gtk_display_get_default)
  V("displayGetMonitorAtSurface", bare_gtk_display_get_monitor_at_surface)
  V("displayGetClipboard", bare_gtk_display_get_clipboard)
  V("displayGetPrimaryClipboard", bare_gtk_display_get_primary_clipboard)

  V("messageDialogNew", bare_gtk_message_dialog_new)
  V("messageDialogText", bare_gtk_message_dialog_text)
  V("messageDialogSecondaryText", bare_gtk_message_dialog_secondary_text)

  V("dialogInit", bare_gtk_dialog_init)
  V("dialogAddButton", bare_gtk_dialog_add_button)
  V("dialogResponse", bare_gtk_dialog_response)

  V("clipboardReadTextAsync", bare_gtk_clipboard_read_text_async)
  V("clipboardSetText", bare_gtk_clipboard_set_text)
  V("clipboardFormats", bare_gtk_clipboard_formats)

  V("contentFormatsNew", bare_gtk_content_formats_new)
  V("contentFormatsGetMimeTypes", bare_gtk_content_formats_get_mime_types)
  V("contentFormatsContainMimeType", bare_gtk_content_formats_contain_mime_type)

  V("cancellableInit", bare_gtk_cancellable_init)
  V("cancellableCancel", bare_gtk_cancellable_cancel)
  V("cancellableIsCancelled", bare_gtk_cancellable_is_cancelled)

  V("monitorGeometry", bare_gtk_monitor_geometry)
  V("monitorScaleFactor", bare_gtk_monitor_scale_factor)
  V("monitorWidthMm", bare_gtk_monitor_width_mm)
  V("monitorHeightMm", bare_gtk_monitor_height_mm)
  V("monitorRefreshRate", bare_gtk_monitor_refresh_rate)
  V("monitorConnector", bare_gtk_monitor_connector)
  V("monitorManufacturer", bare_gtk_monitor_manufacturer)
  V("monitorModel", bare_gtk_monitor_model)
  V("monitorValid", bare_gtk_monitor_valid)

  V("nativeGetSurface", bare_gtk_native_get_surface)
  V("nativeGetSurfaceTransform", bare_gtk_native_get_surface_transform)

  V("surfaceWidth", bare_gtk_surface_width)
  V("surfaceHeight", bare_gtk_surface_height)
  V("surfaceScaleFactor", bare_gtk_surface_scale_factor)
  V("surfaceDisplay", bare_gtk_surface_display)
  V("surfaceGetXid", bare_gtk_surface_get_xid)

  V("applicationGetDefault", bare_gtk_application_get_default)
  V("applicationActiveWindow", bare_gtk_application_active_window)
  V("applicationHold", bare_gtk_application_hold)
  V("applicationRelease", bare_gtk_application_release)
  V("applicationAddWindow", bare_gtk_application_add_window)
  V("applicationRemoveWindow", bare_gtk_application_remove_window)

  V("frameClockBeginUpdating", bare_gtk_frame_clock_begin_updating)
  V("frameClockEndUpdating", bare_gtk_frame_clock_end_updating)
  V("frameClockGetFrameCounter", bare_gtk_frame_clock_get_frame_counter)
  V("frameClockGetFrameTime", bare_gtk_frame_clock_get_frame_time)

  V("settingsGetDefault", bare_gtk_settings_get_default)
  V("settingsApplicationPreferDarkTheme", bare_gtk_settings_application_prefer_dark_theme)
  V("settingsXftDpi", bare_gtk_settings_xft_dpi)

  V("styleContextAddProviderForDisplay", bare_gtk_style_context_add_provider_for_display)
  V("styleContextRemoveProviderForDisplay", bare_gtk_style_context_remove_provider_for_display)

  V("contextInit", bare_gtk_context_init)
  V("contextFontDescription", bare_gtk_context_font_description)

  V("layoutNew", bare_gtk_layout_new)
  V("layoutText", bare_gtk_layout_text)
  V("layoutSetMarkup", bare_gtk_layout_set_markup)
  V("layoutWrap", bare_gtk_layout_wrap)
  V("layoutWidth", bare_gtk_layout_width)
  V("layoutFontDescription", bare_gtk_layout_font_description)
  V("layoutGetPixelSize", bare_gtk_layout_get_pixel_size)
  V("layoutGetLineCount", bare_gtk_layout_get_line_count)

  V("fontDescriptionNew", bare_gtk_font_description_new)
  V("fontDescriptionCopy", bare_gtk_font_description_copy)
  V("fontDescriptionFamily", bare_gtk_font_description_family)
  V("fontDescriptionSetAbsoluteSize", bare_gtk_font_description_set_absolute_size)

  V("windowInit", bare_gtk_window_init)
  V("windowRetain", bare_gtk_window_retain)
  V("windowClose", bare_gtk_window_close)
  V("windowDestroy", bare_gtk_window_destroy)
  V("windowPresent", bare_gtk_window_present)
  V("windowIsActive", bare_gtk_window_is_active)
  V("windowTitle", bare_gtk_window_title)
  V("windowDefaultWidth", bare_gtk_window_default_width)
  V("windowDefaultHeight", bare_gtk_window_default_height)
  V("windowChild", bare_gtk_window_child)
#undef R
#undef V

  bare_gtk_constants(env, exports);

#define V(name, n) \
  { \
    js_value_t *val; \
    err = js_create_uint32(env, n, &val); \
    assert(err == 0); \
    err = js_set_named_property(env, exports, name, val); \
    assert(err == 0); \
  }

  V("WIDGET_EVENT_HIDE", bare_gtk_widget_event_hide)
  V("WIDGET_EVENT_NOTIFY_SCALE_FACTOR", bare_gtk_widget_event_notify_scale_factor)
  V("WIDGET_EVENT_NOTIFY_HAS_FOCUS", bare_gtk_widget_event_notify_has_focus)

  V("WINDOW_EVENT_CLOSE_REQUEST", bare_gtk_window_event_close_request)

  V("DIALOG_EVENT_RESPONSE", bare_gtk_dialog_event_response)

  V("EDITABLE_EVENT_CHANGED", bare_gtk_editable_event_changed)
  V("EDITABLE_EVENT_NOTIFY_CURSOR_POSITION", bare_gtk_editable_event_notify_cursor_position)
  V("EDITABLE_EVENT_INSERT_TEXT", bare_gtk_editable_event_insert_text)
  V("EDITABLE_EVENT_DELETE_TEXT", bare_gtk_editable_event_delete_text)

  V("ENTRY_EVENT_ACTIVATE", bare_gtk_entry_event_activate)

  V("SWITCH_EVENT_NOTIFY_ACTIVE", bare_gtk_switch_event_notify_active)

  V("TEXT_BUFFER_EVENT_CHANGED", bare_gtk_text_buffer_event_changed)
  V("TEXT_BUFFER_EVENT_NOTIFY_CURSOR_POSITION", bare_gtk_text_buffer_event_notify_cursor_position)
  V("TEXT_BUFFER_EVENT_INSERT_TEXT", bare_gtk_text_buffer_event_insert_text)
  V("TEXT_BUFFER_EVENT_DELETE_RANGE", bare_gtk_text_buffer_event_delete_range)

  V("ADJUSTMENT_EVENT_VALUE_CHANGED", bare_gtk_adjustment_event_value_changed)

  V("EVENT_CONTROLLER_FOCUS_EVENT_ENTER", bare_gtk_event_controller_focus_event_enter)
  V("EVENT_CONTROLLER_FOCUS_EVENT_LEAVE", bare_gtk_event_controller_focus_event_leave)

  V("EVENT_CONTROLLER_MOTION_EVENT_MOTION", bare_gtk_event_controller_motion_event_motion)
  V("EVENT_CONTROLLER_MOTION_EVENT_ENTER", bare_gtk_event_controller_motion_event_enter)
  V("EVENT_CONTROLLER_MOTION_EVENT_LEAVE", bare_gtk_event_controller_motion_event_leave)

  V("GESTURE_EVENT_CANCEL", bare_gtk_gesture_event_cancel)

  V("GESTURE_CLICK_EVENT_PRESSED", bare_gtk_gesture_click_event_pressed)
  V("GESTURE_CLICK_EVENT_RELEASED", bare_gtk_gesture_click_event_released)

  V("GESTURE_DRAG_EVENT_DRAG_BEGIN", bare_gtk_gesture_drag_event_drag_begin)
  V("GESTURE_DRAG_EVENT_DRAG_UPDATE", bare_gtk_gesture_drag_event_drag_update)
  V("GESTURE_DRAG_EVENT_DRAG_END", bare_gtk_gesture_drag_event_drag_end)

  V("FRAME_CLOCK_EVENT_AFTER_PAINT", bare_gtk_frame_clock_event_after_paint)
  V("FRAME_CLOCK_EVENT_UPDATE", bare_gtk_frame_clock_event_update)

  V("SETTINGS_EVENT_NOTIFY_APPLICATION_PREFER_DARK_THEME", bare_gtk_settings_event_notify_application_prefer_dark_theme)
  V("SETTINGS_EVENT_NOTIFY_XFT_DPI", bare_gtk_settings_event_notify_xft_dpi)

  V("FRAME_LAYOUT_EVENT_RESIZE", bare_gtk_frame_layout_event_resize)
#undef V

  return exports;
}

BARE_MODULE(bare_gtk, bare_gtk_exports)
