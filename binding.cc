#include <assert.h>
#include <bare.h>
#include <js.h>
#include <utf.h>

#include "lib/bridging.h"
#include "lib/app-window.h"
#include "lib/application.h"
#include "lib/bitmap-image.h"
#include "lib/canvas-geometry.h"
#include "lib/canvas-path-builder.h"
#include "lib/canvas.h"
#include "lib/clipboard.h"
#include "lib/composition-color-brush.h"
#include "lib/composition-geometric-clip.h"
#include "lib/composition-object.h"
#include "lib/composition-path.h"
#include "lib/composition-rounded-rectangle-geometry.h"
#include "lib/composition-shape-collection.h"
#include "lib/composition-shape.h"
#include "lib/composition-sprite-shape.h"
#include "lib/composition-target.h"
#include "lib/composition-visual-surface.h"
#include "lib/compositor.h"
#include "lib/content-control.h"
#include "lib/content-dialog.h"
#include "lib/content-island-environment.h"
#include "lib/control.h"
#include "lib/core-web-view2-settings.h"
#include "lib/core-web-view2.h"
#include "lib/data-package-view.h"
#include "lib/data-package.h"
#include "lib/display-area.h"
#include "lib/drop-shadow.h"
#include "lib/element-composition-preview.h"
#include "lib/event-args.h"
#include "lib/focus-manager.h"
#include "lib/font-family.h"
#include "lib/framework-element.h"
#include "lib/general-transform.h"
#include "lib/image.h"
#include "lib/inline-collection.h"
#include "lib/input-scope.h"
#include "lib/input-system-cursor.h"
#include "lib/package-manager.h"
#include "lib/panel.h"
#include "lib/password-box.h"
#include "lib/progress-ring.h"
#include "lib/resource-dictionary.h"
#include "lib/scroll-viewer.h"
#include "lib/shape-visual.h"
#include "lib/solid-color-brush.h"
#include "lib/sprite-visual.h"
#include "lib/text-block.h"
#include "lib/text-box.h"
#include "lib/text-element.h"
#include "lib/toggle-switch.h"
#include "lib/ui-element-collection.h"
#include "lib/ui-element.h"
#include "lib/ui-settings.h"
#include "lib/visual.h"
#include "lib/web-view2.h"
#include "lib/win32-interop.h"
#include "lib/window.h"
#include "lib/xaml-root.h"
#include "lib/enums.h"
#include "lib/runtime-class.h"

static js_value_t *
bare_win_ui_exports(js_env_t *env, js_value_t *exports) {
  int err;

  bare_win_ui_state_t *state = bare_win_ui_state_create(env, exports);

#define T(name, fn, typed, ...) \
  { \
    static int args[] = {__VA_ARGS__}; \
    static const js_callback_signature_t signature = {0, js_undefined, sizeof(args) / sizeof(args[0]), args}; \
    js_value_t *val; \
    err = js_create_typed_function(env, name, -1, fn, &signature, reinterpret_cast<const void *>(typed), state, &val); \
    assert(err == 0); \
    err = js_set_named_property(env, exports, name, val); \
    assert(err == 0); \
  }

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

  R("claim", bare_winrt_claim)
  R("wrapper", bare_winrt_wrapper)
  R("registrySize", bare_winrt_registry_size)
  R("handle", bare_winrt_handle)
  R("adopt", bare_winrt_adopt)

  V("runtimeClass", bare_win_ui_runtime_class)
  V("events", bare_win_ui_events)

  V("appWindowId", bare_win_ui_app_window_id)
  V("appWindowSize", bare_win_ui_app_window_size)
  V("appWindowPosition", bare_win_ui_app_window_position)
  V("appWindowIsVisible", bare_win_ui_app_window_is_visible)
  V("appWindowShow", bare_win_ui_app_window_show)
  V("appWindowHide", bare_win_ui_app_window_hide)
  V("appWindowResize", bare_win_ui_app_window_resize)
  V("appWindowResizeClient", bare_win_ui_app_window_resize_client)
  V("appWindowClientSize", bare_win_ui_app_window_client_size)
  V("appWindowListen", bare_win_ui_app_window_listen)
  V("applicationCurrent", bare_win_ui_application_current)
  V("applicationDispatcherShutdownMode", bare_win_ui_application_dispatcher_shutdown_mode)
  V("bitmapImageInit", bare_win_ui_bitmap_image_init)
  V("bitmapImageListen", bare_win_ui_bitmap_image_listen)
  V("bitmapImageUriSource", bare_win_ui_bitmap_image_uri_source)
  V("bitmapSourcePixelWidth", bare_win_ui_bitmap_source_pixel_width)
  V("bitmapSourcePixelHeight", bare_win_ui_bitmap_source_pixel_height)
  V("canvasGeometryCreatePath", bare_win_ui_canvas_geometry_create_path)
  V("canvasDeviceInit", bare_win_ui_canvas_device_init)
  V("canvasDeviceGetSharedDevice", bare_win_ui_canvas_device_get_shared_device)
  V("canvasPathBuilderInit", bare_win_ui_canvas_path_builder_init)
  V("canvasPathBuilderBeginFigure", bare_win_ui_canvas_path_builder_begin_figure)
  V("canvasPathBuilderAddLine", bare_win_ui_canvas_path_builder_add_line)
  V("canvasPathBuilderAddCubicBezier", bare_win_ui_canvas_path_builder_add_cubic_bezier)
  V("canvasPathBuilderAddArc", bare_win_ui_canvas_path_builder_add_arc)
  V("canvasPathBuilderEndFigure", bare_win_ui_canvas_path_builder_end_figure)
  V("canvasInit", bare_win_ui_canvas_init)
  V("canvasGetLeft", bare_win_ui_canvas_get_left)
  T("canvasSetLeft", bare_win_ui_canvas_set_left, bare_win_ui_canvas_set_left_typed, js_object, js_uint32, js_float64)
  V("canvasGetTop", bare_win_ui_canvas_get_top)
  T("canvasSetTop", bare_win_ui_canvas_set_top, bare_win_ui_canvas_set_top_typed, js_object, js_uint32, js_float64)
  V("canvasSetZIndex", bare_win_ui_canvas_set_z_index)
  V("clipboardGetContent", bare_win_ui_clipboard_get_content)
  V("clipboardSetContent", bare_win_ui_clipboard_set_content)
  V("clipboardClear", bare_win_ui_clipboard_clear)
  V("clipboardFlush", bare_win_ui_clipboard_flush)
  V("compositionColorBrushColor", bare_win_ui_composition_color_brush_color)
  V("compositionGeometricClipGeometry", bare_win_ui_composition_geometric_clip_geometry)
  V("compositionObjectCompositor", bare_win_ui_composition_object_compositor)
  V("compositionPathInit", bare_win_ui_composition_path_init)
  V("compositionPathGeometryPath", bare_win_ui_composition_path_geometry_path)
  T("compositionRoundedRectangleGeometrySize", bare_win_ui_composition_rounded_rectangle_geometry_size, bare_win_ui_composition_rounded_rectangle_geometry_size_typed, js_object, js_uint32, js_float64, js_float64)
  V("compositionRoundedRectangleGeometryCornerRadius", bare_win_ui_composition_rounded_rectangle_geometry_corner_radius)
  V("compositionRoundedRectangleGeometryOffset", bare_win_ui_composition_rounded_rectangle_geometry_offset)
  V("compositionShapeCollectionSize", bare_win_ui_composition_shape_collection_size)
  V("compositionShapeCollectionGetAt", bare_win_ui_composition_shape_collection_get_at)
  V("compositionShapeCollectionIndexOf", bare_win_ui_composition_shape_collection_index_of)
  V("compositionShapeCollectionAppend", bare_win_ui_composition_shape_collection_append)
  V("compositionShapeCollectionInsertAt", bare_win_ui_composition_shape_collection_insert_at)
  V("compositionShapeCollectionRemoveAt", bare_win_ui_composition_shape_collection_remove_at)
  V("compositionShapeCollectionClear", bare_win_ui_composition_shape_collection_clear)
  V("compositionShapeOffset", bare_win_ui_composition_shape_offset)
  V("compositionSpriteShapeGeometry", bare_win_ui_composition_sprite_shape_geometry)
  V("compositionSpriteShapeFillBrush", bare_win_ui_composition_sprite_shape_fill_brush)
  V("compositionSpriteShapeStrokeBrush", bare_win_ui_composition_sprite_shape_stroke_brush)
  V("compositionSpriteShapeStrokeThickness", bare_win_ui_composition_sprite_shape_stroke_thickness)
  V("compositionSpriteShapeStrokeDashArray", bare_win_ui_composition_sprite_shape_stroke_dash_array)
  V("compositionStrokeDashArraySize", bare_win_ui_composition_stroke_dash_array_size)
  V("compositionStrokeDashArrayGetAt", bare_win_ui_composition_stroke_dash_array_get_at)
  V("compositionStrokeDashArrayIndexOf", bare_win_ui_composition_stroke_dash_array_index_of)
  V("compositionStrokeDashArraySetAt", bare_win_ui_composition_stroke_dash_array_set_at)
  V("compositionStrokeDashArrayInsertAt", bare_win_ui_composition_stroke_dash_array_insert_at)
  V("compositionStrokeDashArrayRemoveAt", bare_win_ui_composition_stroke_dash_array_remove_at)
  V("compositionStrokeDashArrayAppend", bare_win_ui_composition_stroke_dash_array_append)
  V("compositionStrokeDashArrayRemoveAtEnd", bare_win_ui_composition_stroke_dash_array_remove_at_end)
  V("compositionStrokeDashArrayClear", bare_win_ui_composition_stroke_dash_array_clear)
  V("compositionTargetListen", bare_win_ui_composition_target_listen)
  V("compositionVisualSurfaceSourceVisual", bare_win_ui_composition_visual_surface_source_visual)
  V("compositionVisualSurfaceSourceSize", bare_win_ui_composition_visual_surface_source_size)
  V("compositionVisualSurfaceSourceOffset", bare_win_ui_composition_visual_surface_source_offset)
  V("compositorInit", bare_win_ui_compositor_init)
  V("compositorCreateShapeVisual", bare_win_ui_compositor_create_shape_visual)
  V("compositorCreateRoundedRectangleGeometry", bare_win_ui_compositor_create_rounded_rectangle_geometry)
  V("compositorCreateSpriteShape", bare_win_ui_compositor_create_sprite_shape)
  V("compositorCreateGeometricClip", bare_win_ui_compositor_create_geometric_clip)
  V("compositorCreateColorBrush", bare_win_ui_compositor_create_color_brush)
  V("compositorCreateSpriteVisual", bare_win_ui_compositor_create_sprite_visual)
  V("compositorCreateDropShadow", bare_win_ui_compositor_create_drop_shadow)
  V("compositorCreateVisualSurface", bare_win_ui_compositor_create_visual_surface)
  V("compositorCreateSurfaceBrush", bare_win_ui_compositor_create_surface_brush)
  V("compositorCreatePathGeometry", bare_win_ui_compositor_create_path_geometry)
  V("contentControlInit", bare_win_ui_content_control_init)
  V("contentControlContent", bare_win_ui_content_control_content)
  V("contentDialogInit", bare_win_ui_content_dialog_init)
  V("contentDialogPrimaryButtonText", bare_win_ui_content_dialog_primary_button_text)
  V("contentDialogSecondaryButtonText", bare_win_ui_content_dialog_secondary_button_text)
  V("contentDialogCloseButtonText", bare_win_ui_content_dialog_close_button_text)
  V("contentDialogTitle", bare_win_ui_content_dialog_title)
  V("contentDialogDefaultButton", bare_win_ui_content_dialog_default_button)
  V("contentDialogShowAsync", bare_win_ui_content_dialog_show_async)
  V("contentDialogHide", bare_win_ui_content_dialog_hide)
  V("contentIslandEnvironmentAppWindowId", bare_win_ui_content_island_environment_app_window_id)
  V("controlIsEnabled", bare_win_ui_control_is_enabled)
  V("controlBackground", bare_win_ui_control_background)
  V("controlBorderBrush", bare_win_ui_control_border_brush)
  V("controlForeground", bare_win_ui_control_foreground)
  V("controlBorderThickness", bare_win_ui_control_border_thickness)
  V("controlGetTemplateChild", bare_win_ui_control_get_template_child)
  V("controlPadding", bare_win_ui_control_padding)
  V("controlCornerRadius", bare_win_ui_control_corner_radius)
  V("controlVerticalContentAlignment", bare_win_ui_control_vertical_content_alignment)
  V("controlHorizontalContentAlignment", bare_win_ui_control_horizontal_content_alignment)
  V("coreWebView2SettingsAreDevToolsEnabled", bare_win_ui_core_web_view2_settings_are_dev_tools_enabled)
  V("coreWebView2Settings", bare_win_ui_core_web_view2_settings)
  V("coreWebView2Navigate", bare_win_ui_core_web_view2_navigate)
  V("coreWebView2NavigateToString", bare_win_ui_core_web_view2_navigate_to_string)
  V("coreWebView2OpenDevToolsWindow", bare_win_ui_core_web_view2_open_dev_tools_window)
  V("dataPackageViewContains", bare_win_ui_data_package_view_contains)
  V("dataPackageViewGetTextAsync", bare_win_ui_data_package_view_get_text_async)
  V("dataPackageViewRequestedOperation", bare_win_ui_data_package_view_requested_operation)
  V("standardDataFormats", bare_win_ui_standard_data_formats)
  V("dataPackageInit", bare_win_ui_data_package_init)
  V("dataPackageSetText", bare_win_ui_data_package_set_text)
  V("dataPackageRequestedOperation", bare_win_ui_data_package_requested_operation)
  V("dataPackageGetView", bare_win_ui_data_package_get_view)
  V("displayAreaPrimary", bare_win_ui_display_area_primary)
  V("displayAreaGetFromWindowId", bare_win_ui_display_area_get_from_window_id)
  V("displayAreaOuterBounds", bare_win_ui_display_area_outer_bounds)
  V("displayAreaWorkArea", bare_win_ui_display_area_work_area)
  V("displayAreaIsPrimary", bare_win_ui_display_area_is_primary)
  V("dropShadowColor", bare_win_ui_drop_shadow_color)
  V("dropShadowOffset", bare_win_ui_drop_shadow_offset)
  V("dropShadowBlurRadius", bare_win_ui_drop_shadow_blur_radius)
  V("dropShadowOpacity", bare_win_ui_drop_shadow_opacity)
  V("dropShadowMask", bare_win_ui_drop_shadow_mask)
  V("elementCompositionPreviewGetElementVisual", bare_win_ui_element_composition_preview_get_element_visual)
  V("elementCompositionPreviewGetElementChildVisual", bare_win_ui_element_composition_preview_get_element_child_visual)
  V("elementCompositionPreviewSetElementChildVisual", bare_win_ui_element_composition_preview_set_element_child_visual)
  V("routedEventArgsInit", bare_win_ui_routed_event_args_init)
  V("routedEventArgsOriginalSource", bare_win_ui_routed_event_args_original_source)
  V("pointerRoutedEventArgsPointer", bare_win_ui_pointer_routed_event_args_pointer)
  V("pointerRoutedEventArgsHandled", bare_win_ui_pointer_routed_event_args_handled)
  V("pointerRoutedEventArgsGetCurrentPoint", bare_win_ui_pointer_routed_event_args_get_current_point)
  V("keyRoutedEventArgsKey", bare_win_ui_key_routed_event_args_key)
  V("keyRoutedEventArgsOriginalKey", bare_win_ui_key_routed_event_args_original_key)
  V("keyRoutedEventArgsHandled", bare_win_ui_key_routed_event_args_handled)
  V("exceptionRoutedEventArgsErrorMessage", bare_win_ui_exception_routed_event_args_error_message)
  V("textBoxTextChangingEventArgsIsContentChanging", bare_win_ui_text_box_text_changing_event_args_is_content_changing)
  V("scrollViewerViewChangedEventArgsInit", bare_win_ui_scroll_viewer_view_changed_event_args_init)
  V("scrollViewerViewChangedEventArgsIsIntermediate", bare_win_ui_scroll_viewer_view_changed_event_args_is_intermediate)
  V("windowSizeChangedEventArgsSize", bare_win_ui_window_size_changed_event_args_size)
  V("windowSizeChangedEventArgsHandled", bare_win_ui_window_size_changed_event_args_handled)
  V("appWindowClosingEventArgsCancel", bare_win_ui_app_window_closing_event_args_cancel)
  V("renderingEventArgsRenderingTime", bare_win_ui_rendering_event_args_rendering_time)
  V("pointerPointerId", bare_win_ui_pointer_pointer_id)
  V("pointerPointerDeviceType", bare_win_ui_pointer_pointer_device_type)
  V("pointerIsInContact", bare_win_ui_pointer_is_in_contact)
  V("pointerIsInRange", bare_win_ui_pointer_is_in_range)
  V("pointerPointPosition", bare_win_ui_pointer_point_position)
  V("pointerPointPointerId", bare_win_ui_pointer_point_pointer_id)
  V("pointerPointPointerDeviceType", bare_win_ui_pointer_point_pointer_device_type)
  V("pointerPointIsInContact", bare_win_ui_pointer_point_is_in_contact)
  V("pointerPointFrameId", bare_win_ui_pointer_point_frame_id)
  V("pointerPointTimestamp", bare_win_ui_pointer_point_timestamp)
  V("focusManagerTryMoveFocus", bare_win_ui_focus_manager_try_move_focus)
  V("findNextElementOptionsInit", bare_win_ui_find_next_element_options_init)
  V("findNextElementOptionsSearchRoot", bare_win_ui_find_next_element_options_search_root)
  V("fontFamilyInit", bare_win_ui_font_family_init)
  V("fontFamilySource", bare_win_ui_font_family_source)
  T("frameworkElementWidth", bare_win_ui_framework_element_width, bare_win_ui_framework_element_width_typed, js_object, js_uint32, js_float64)
  T("frameworkElementHeight", bare_win_ui_framework_element_height, bare_win_ui_framework_element_height_typed, js_object, js_uint32, js_float64)
  V("frameworkElementResources", bare_win_ui_framework_element_resources)
  V("frameworkElementListen", bare_win_ui_framework_element_listen)
  V("frameworkElementMinWidth", bare_win_ui_framework_element_min_width)
  V("frameworkElementMinHeight", bare_win_ui_framework_element_min_height)
  V("frameworkElementActualWidth", bare_win_ui_framework_element_actual_width)
  V("frameworkElementActualHeight", bare_win_ui_framework_element_actual_height)
  V("frameworkElementRequestedTheme", bare_win_ui_framework_element_requested_theme)
  V("frameworkElementActualTheme", bare_win_ui_framework_element_actual_theme)
  V("frameworkElementParent", bare_win_ui_framework_element_parent)
  V("frameworkElementVerticalAlignment", bare_win_ui_framework_element_vertical_alignment)
  V("frameworkElementHorizontalAlignment", bare_win_ui_framework_element_horizontal_alignment)
  V("generalTransformTransformPoint", bare_win_ui_general_transform_transform_point)
  V("generalTransformTransformBounds", bare_win_ui_general_transform_transform_bounds)
  V("generalTransformInverse", bare_win_ui_general_transform_inverse)
  V("imageListen", bare_win_ui_image_listen)
  V("imageInit", bare_win_ui_image_init)
  V("imageSource", bare_win_ui_image_source)
  V("imageStretch", bare_win_ui_image_stretch)
  V("inlineCollectionSize", bare_win_ui_inline_collection_size)
  V("inlineCollectionAppend", bare_win_ui_inline_collection_append)
  V("inlineCollectionClear", bare_win_ui_inline_collection_clear)
  V("inputScopeInit", bare_win_ui_input_scope_init)
  V("inputScopeNames", bare_win_ui_input_scope_names)
  V("inputScopeNameInit", bare_win_ui_input_scope_name_init)
  V("inputScopeNameNameValue", bare_win_ui_input_scope_name_name_value)
  V("inputScopeNameVectorSize", bare_win_ui_input_scope_name_vector_size)
  V("inputScopeNameVectorGetAt", bare_win_ui_input_scope_name_vector_get_at)
  V("inputScopeNameVectorIndexOf", bare_win_ui_input_scope_name_vector_index_of)
  V("inputScopeNameVectorAppend", bare_win_ui_input_scope_name_vector_append)
  V("inputScopeNameVectorInsertAt", bare_win_ui_input_scope_name_vector_insert_at)
  V("inputScopeNameVectorRemoveAt", bare_win_ui_input_scope_name_vector_remove_at)
  V("inputScopeNameVectorClear", bare_win_ui_input_scope_name_vector_clear)
  V("inputSystemCursorCreate", bare_win_ui_input_system_cursor_create)
  V("inputSystemCursorCursorShape", bare_win_ui_input_system_cursor_cursor_shape)
  V("packageManagerInit", bare_win_ui_package_manager_init)
  V("addPackageOptionsInit", bare_win_ui_add_package_options_init)
  V("addPackageOptionsForceAppShutdown", bare_win_ui_add_package_options_force_app_shutdown)
  V("addPackageOptionsDeferRegistrationWhenPackagesAreInUse", bare_win_ui_add_package_options_defer_registration_when_packages_are_in_use)
  V("deploymentResultErrorText", bare_win_ui_deployment_result_error_text)
  V("deploymentResultExtendedErrorCode", bare_win_ui_deployment_result_extended_error_code)
  V("deploymentResultIsRegistered", bare_win_ui_deployment_result_is_registered)
  V("packageManagerAddPackageByUriAsync", bare_win_ui_package_manager_add_package_by_uri_async)
  V("panelChildren", bare_win_ui_panel_children)
  V("panelBackground", bare_win_ui_panel_background)
  V("passwordBoxListen", bare_win_ui_password_box_listen)
  V("passwordBoxInit", bare_win_ui_password_box_init)
  V("passwordBoxPasswordRevealMode", bare_win_ui_password_box_password_reveal_mode)
  V("passwordBoxPassword", bare_win_ui_password_box_password)
  V("passwordBoxPlaceholderText", bare_win_ui_password_box_placeholder_text)
  V("progressRingInit", bare_win_ui_progress_ring_init)
  V("progressRingIsActive", bare_win_ui_progress_ring_is_active)
  V("resourceDictionaryInit", bare_win_ui_resource_dictionary_init)
  V("resourceDictionarySize", bare_win_ui_resource_dictionary_size)
  V("resourceDictionaryLookup", bare_win_ui_resource_dictionary_lookup)
  V("resourceDictionaryHasKey", bare_win_ui_resource_dictionary_has_key)
  V("resourceDictionaryInsert", bare_win_ui_resource_dictionary_insert)
  V("resourceDictionaryRemove", bare_win_ui_resource_dictionary_remove)
  V("resourceDictionaryClear", bare_win_ui_resource_dictionary_clear)
  V("scrollViewerListen", bare_win_ui_scroll_viewer_listen)
  V("scrollViewerInit", bare_win_ui_scroll_viewer_init)
  V("scrollViewerHorizontalOffset", bare_win_ui_scroll_viewer_horizontal_offset)
  V("scrollViewerVerticalOffset", bare_win_ui_scroll_viewer_vertical_offset)
  V("scrollViewerExtentWidth", bare_win_ui_scroll_viewer_extent_width)
  V("scrollViewerExtentHeight", bare_win_ui_scroll_viewer_extent_height)
  V("scrollViewerViewportWidth", bare_win_ui_scroll_viewer_viewport_width)
  V("scrollViewerViewportHeight", bare_win_ui_scroll_viewer_viewport_height)
  V("scrollViewerScrollableWidth", bare_win_ui_scroll_viewer_scrollable_width)
  V("scrollViewerScrollableHeight", bare_win_ui_scroll_viewer_scrollable_height)
  V("scrollViewerChangeView", bare_win_ui_scroll_viewer_change_view)
  V("scrollViewerHorizontalScrollMode", bare_win_ui_scroll_viewer_horizontal_scroll_mode)
  V("scrollViewerVerticalScrollMode", bare_win_ui_scroll_viewer_vertical_scroll_mode)
  V("scrollViewerHorizontalScrollBarVisibility", bare_win_ui_scroll_viewer_horizontal_scroll_bar_visibility)
  V("scrollViewerVerticalScrollBarVisibility", bare_win_ui_scroll_viewer_vertical_scroll_bar_visibility)
  V("shapeVisualShapes", bare_win_ui_shape_visual_shapes)
  V("solidColorBrushInit", bare_win_ui_solid_color_brush_init)
  V("solidColorBrushColor", bare_win_ui_solid_color_brush_color)
  V("spriteVisualBrush", bare_win_ui_sprite_visual_brush)
  V("spriteVisualShadow", bare_win_ui_sprite_visual_shadow)
  V("textBlockInit", bare_win_ui_text_block_init)
  V("textBlockText", bare_win_ui_text_block_text)
  V("textBlockFontSize", bare_win_ui_text_block_font_size)
  V("textBlockLineHeight", bare_win_ui_text_block_line_height)
  V("textBlockLineStackingStrategy", bare_win_ui_text_block_line_stacking_strategy)
  V("textBlockFontFamily", bare_win_ui_text_block_font_family)
  V("textBlockForeground", bare_win_ui_text_block_foreground)
  V("textBlockTextAlignment", bare_win_ui_text_block_text_alignment)
  V("textBlockTextWrapping", bare_win_ui_text_block_text_wrapping)
  V("textBlockInlines", bare_win_ui_text_block_inlines)
  V("textBlockMaxLines", bare_win_ui_text_block_max_lines)
  V("textBlockTextTrimming", bare_win_ui_text_block_text_trimming)
  V("textBoxListen", bare_win_ui_text_box_listen)
  V("textBoxInit", bare_win_ui_text_box_init)
  V("textBoxText", bare_win_ui_text_box_text)
  V("textBoxPlaceholderText", bare_win_ui_text_box_placeholder_text)
  V("textBoxIsReadOnly", bare_win_ui_text_box_is_read_only)
  V("textBoxAcceptsReturn", bare_win_ui_text_box_accepts_return)
  V("textBoxIsSpellCheckEnabled", bare_win_ui_text_box_is_spell_check_enabled)
  V("textBoxSelectionStart", bare_win_ui_text_box_selection_start)
  V("textBoxSelectionLength", bare_win_ui_text_box_selection_length)
  V("textBoxTextWrapping", bare_win_ui_text_box_text_wrapping)
  V("textBoxPlaceholderForeground", bare_win_ui_text_box_placeholder_foreground)
  V("textBoxInputScope", bare_win_ui_text_box_input_scope)
  V("textBoxTextAlignment", bare_win_ui_text_box_text_alignment)
  V("textElementFontSize", bare_win_ui_text_element_font_size)
  V("textElementTextDecorations", bare_win_ui_text_element_text_decorations)
  V("textElementCharacterSpacing", bare_win_ui_text_element_character_spacing)
  V("textElementFontFamily", bare_win_ui_text_element_font_family)
  V("textElementFontWeight", bare_win_ui_text_element_font_weight)
  V("textElementFontStyle", bare_win_ui_text_element_font_style)
  V("textElementForeground", bare_win_ui_text_element_foreground)
  V("runInit", bare_win_ui_run_init)
  V("runText", bare_win_ui_run_text)
  V("toggleSwitchListen", bare_win_ui_toggle_switch_listen)
  V("toggleSwitchInit", bare_win_ui_toggle_switch_init)
  V("toggleSwitchIsOn", bare_win_ui_toggle_switch_is_on)
  V("toggleSwitchOnContent", bare_win_ui_toggle_switch_on_content)
  V("toggleSwitchOffContent", bare_win_ui_toggle_switch_off_content)
  V("uiElementCollectionSize", bare_win_ui_ui_element_collection_size)
  V("uiElementCollectionGetAt", bare_win_ui_ui_element_collection_get_at)
  V("uiElementCollectionIndexOf", bare_win_ui_ui_element_collection_index_of)
  V("uiElementCollectionAppend", bare_win_ui_ui_element_collection_append)
  V("uiElementCollectionInsertAt", bare_win_ui_ui_element_collection_insert_at)
  V("uiElementCollectionRemoveAt", bare_win_ui_ui_element_collection_remove_at)
  V("uiElementCollectionClear", bare_win_ui_ui_element_collection_clear)
  T("uiElementOpacity", bare_win_ui_ui_element_opacity, bare_win_ui_ui_element_opacity_typed, js_object, js_uint32, js_float64)
  V("uiElementListen", bare_win_ui_ui_element_listen)
  V("uiElementMeasure", bare_win_ui_ui_element_measure)
  V("uiElementUpdateLayout", bare_win_ui_ui_element_update_layout)
  V("uiElementDesiredSize", bare_win_ui_ui_element_desired_size)
  V("uiElementProtectedCursor", bare_win_ui_ui_element_protected_cursor)
  V("uiElementTransformToVisual", bare_win_ui_ui_element_transform_to_visual)
  V("uiElementXamlRoot", bare_win_ui_ui_element_xaml_root)
  V("uiElementCapturePointer", bare_win_ui_ui_element_capture_pointer)
  V("uiElementReleasePointerCaptures", bare_win_ui_ui_element_release_pointer_captures)
  V("uiElementIsHitTestVisible", bare_win_ui_ui_element_is_hit_test_visible)
  V("uiElementTransformMatrix", bare_win_ui_ui_element_transform_matrix)
  V("uiElementFocus", bare_win_ui_ui_element_focus)
  V("uiElementUseSystemFocusVisuals", bare_win_ui_ui_element_use_system_focus_visuals)
  V("uiSettingsInit", bare_win_ui_ui_settings_init)
  V("uiSettingsTextScaleFactor", bare_win_ui_ui_settings_text_scale_factor)
  T("visualSize", bare_win_ui_visual_size, bare_win_ui_visual_size_typed, js_object, js_uint32, js_float64, js_float64)
  V("visualClip", bare_win_ui_visual_clip)
  V("visualTransformMatrix", bare_win_ui_visual_transform_matrix)
  V("webView2Init", bare_win_ui_web_view2_init)
  V("webView2CoreWebView2", bare_win_ui_web_view2_core_web_view2)
  V("webView2EnsureCoreWebView2Async", bare_win_ui_web_view2_ensure_core_web_view2_async)
  V("webView2Source", bare_win_ui_web_view2_source)
  V("webView2NavigateToString", bare_win_ui_web_view2_navigate_to_string)
  V("webView2Reload", bare_win_ui_web_view2_reload)
  V("webView2GoBack", bare_win_ui_web_view2_go_back)
  V("webView2GoForward", bare_win_ui_web_view2_go_forward)
  V("win32InteropGetWindowFromWindowId", bare_win_ui_win32_interop_get_window_from_window_id)
  V("win32InteropGetWindowIdFromWindow", bare_win_ui_win32_interop_get_window_id_from_window)
  V("windowInit", bare_win_ui_window_init)
  V("windowTitle", bare_win_ui_window_title)
  V("windowContent", bare_win_ui_window_content)
  V("windowBounds", bare_win_ui_window_bounds)
  V("windowAppWindow", bare_win_ui_window_app_window)
  V("windowActivate", bare_win_ui_window_activate)
  V("windowClose", bare_win_ui_window_close)
  V("windowListen", bare_win_ui_window_listen)
  V("xamlRootListen", bare_win_ui_xaml_root_listen)
  V("xamlRootContent", bare_win_ui_xaml_root_content)
  V("xamlRootSize", bare_win_ui_xaml_root_size)
  V("xamlRootRasterizationScale", bare_win_ui_xaml_root_rasterization_scale)
  V("xamlRootContentIslandEnvironment", bare_win_ui_xaml_root_content_island_environment)
  V("xamlRootIsHostVisible", bare_win_ui_xaml_root_is_host_visible)

#undef R
#undef V
#undef T

  err = js_set_named_property(env, exports, "enums", bare_win_ui_enums(env));
  assert(err == 0);

  return exports;
}

BARE_MODULE(bare_win_ui, bare_win_ui_exports)
