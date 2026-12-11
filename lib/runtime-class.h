#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

// Every class that is bound and can have an instance, each with the name that
// `index.js` exports it under. An object is wrapped as the first that it is, so
// a class must come before its bases.
#define BARE_WIN_UI_RUNTIME_CLASSES(V) \
  V(winrt::Microsoft::UI::Xaml::Controls::TextBox, "TextBox") \
  V(winrt::Microsoft::UI::Xaml::Controls::PasswordBox, "PasswordBox") \
  V(winrt::Microsoft::UI::Xaml::Controls::ToggleSwitch, "ToggleSwitch") \
  V(winrt::Microsoft::UI::Xaml::Controls::ProgressRing, "ProgressRing") \
  V(winrt::Microsoft::UI::Xaml::Controls::ScrollViewer, "ScrollViewer") \
  V(winrt::Microsoft::UI::Xaml::Controls::ContentDialog, "ContentDialog") \
  V(winrt::Microsoft::UI::Xaml::Controls::ContentControl, "ContentControl") \
  V(winrt::Microsoft::UI::Xaml::Controls::Control, "Control") \
  V(winrt::Microsoft::UI::Xaml::Controls::Canvas, "Canvas") \
  V(winrt::Microsoft::UI::Xaml::Controls::Panel, "Panel") \
  V(winrt::Microsoft::UI::Xaml::Controls::TextBlock, "TextBlock") \
  V(winrt::Microsoft::UI::Xaml::Controls::Image, "Image") \
  V(winrt::Microsoft::UI::Xaml::Controls::WebView2, "WebView2") \
  V(winrt::Microsoft::UI::Xaml::FrameworkElement, "FrameworkElement") \
  V(winrt::Microsoft::UI::Xaml::UIElement, "UIElement") \
  V(winrt::Microsoft::UI::Xaml::Media::SolidColorBrush, "SolidColorBrush") \
  V(winrt::Microsoft::UI::Xaml::Media::Brush, "Brush") \
  V(winrt::Microsoft::UI::Xaml::Media::Imaging::BitmapImage, "BitmapImage") \
  V(winrt::Microsoft::UI::Xaml::Media::Imaging::BitmapSource, "BitmapSource") \
  V(winrt::Microsoft::UI::Xaml::Media::ImageSource, "ImageSource") \
  V(winrt::Microsoft::UI::Xaml::Documents::Run, "Run") \
  V(winrt::Microsoft::UI::Xaml::Documents::Inline, "Inline") \
  V(winrt::Microsoft::UI::Xaml::Documents::TextElement, "TextElement") \
  V(winrt::Microsoft::UI::Xaml::ResourceDictionary, "ResourceDictionary") \
  V(winrt::Microsoft::UI::Xaml::Input::InputScope, "InputScope") \
  V(winrt::Microsoft::UI::Xaml::Input::InputScopeName, "InputScopeName") \
  V(winrt::Microsoft::UI::Xaml::Media::GeneralTransform, "GeneralTransform") \
  V(winrt::Microsoft::UI::Xaml::DependencyObject, "DependencyObject") \
  V(winrt::Microsoft::UI::Xaml::Input::PointerRoutedEventArgs, "PointerRoutedEventArgs") \
  V(winrt::Microsoft::UI::Xaml::Input::KeyRoutedEventArgs, "KeyRoutedEventArgs") \
  V(winrt::Microsoft::UI::Xaml::ExceptionRoutedEventArgs, "ExceptionRoutedEventArgs") \
  V(winrt::Microsoft::UI::Xaml::Controls::TextChangedEventArgs, "TextChangedEventArgs") \
  V(winrt::Microsoft::UI::Xaml::RoutedEventArgs, "RoutedEventArgs") \
  V(winrt::Microsoft::UI::Composition::SpriteVisual, "SpriteVisual") \
  V(winrt::Microsoft::UI::Composition::ShapeVisual, "ShapeVisual") \
  V(winrt::Microsoft::UI::Composition::ContainerVisual, "ContainerVisual") \
  V(winrt::Microsoft::UI::Composition::Visual, "Visual") \
  V(winrt::Microsoft::UI::Composition::CompositionColorBrush, "CompositionColorBrush") \
  V(winrt::Microsoft::UI::Composition::CompositionSurfaceBrush, "CompositionSurfaceBrush") \
  V(winrt::Microsoft::UI::Composition::CompositionBrush, "CompositionBrush") \
  V(winrt::Microsoft::UI::Composition::CompositionRoundedRectangleGeometry, "CompositionRoundedRectangleGeometry") \
  V(winrt::Microsoft::UI::Composition::CompositionPathGeometry, "CompositionPathGeometry") \
  V(winrt::Microsoft::UI::Composition::CompositionGeometry, "CompositionGeometry") \
  V(winrt::Microsoft::UI::Composition::CompositionSpriteShape, "CompositionSpriteShape") \
  V(winrt::Microsoft::UI::Composition::CompositionShape, "CompositionShape") \
  V(winrt::Microsoft::UI::Composition::CompositionGeometricClip, "CompositionGeometricClip") \
  V(winrt::Microsoft::UI::Composition::CompositionClip, "CompositionClip") \
  V(winrt::Microsoft::UI::Composition::DropShadow, "DropShadow") \
  V(winrt::Microsoft::UI::Composition::CompositionShadow, "CompositionShadow") \
  V(winrt::Microsoft::UI::Composition::CompositionVisualSurface, "CompositionVisualSurface") \
  V(winrt::Microsoft::UI::Composition::CompositionShapeCollection, "CompositionShapeCollection") \
  V(winrt::Microsoft::UI::Composition::CompositionStrokeDashArray, "CompositionStrokeDashArray") \
  V(winrt::Microsoft::UI::Composition::CompositionObject, "CompositionObject") \
  V(winrt::Microsoft::UI::Composition::CompositionPath, "CompositionPath") \
  V(winrt::Microsoft::UI::Composition::Compositor, "Compositor") \
  V(winrt::Microsoft::UI::Input::InputSystemCursor, "InputSystemCursor") \
  V(winrt::Microsoft::UI::Input::InputCursor, "InputCursor") \
  V(winrt::Microsoft::UI::Input::PointerPoint, "PointerPoint") \
  V(winrt::Microsoft::UI::Content::ContentIslandEnvironment, "ContentIslandEnvironment") \
  V(winrt::Microsoft::UI::Windowing::AppWindow, "AppWindow") \
  V(winrt::Microsoft::UI::Windowing::DisplayArea, "DisplayArea") \
  V(winrt::Microsoft::UI::Windowing::AppWindowClosingEventArgs, "AppWindowClosingEventArgs") \
  V(winrt::Microsoft::UI::Xaml::Application, "Application") \
  V(winrt::Microsoft::UI::Xaml::Window, "Window") \
  V(winrt::Microsoft::UI::Xaml::XamlRoot, "XamlRoot") \
  V(winrt::Microsoft::UI::Xaml::WindowSizeChangedEventArgs, "WindowSizeChangedEventArgs") \
  V(winrt::Microsoft::UI::Xaml::XamlRootChangedEventArgs, "XamlRootChangedEventArgs") \
  V(winrt::Microsoft::UI::Xaml::Media::FontFamily, "FontFamily") \
  V(winrt::Microsoft::UI::Xaml::Media::RenderingEventArgs, "RenderingEventArgs") \
  V(winrt::Microsoft::UI::Xaml::Input::Pointer, "Pointer") \
  V(winrt::Microsoft::UI::Xaml::Input::FindNextElementOptions, "FindNextElementOptions") \
  V(winrt::Microsoft::UI::Xaml::Controls::ScrollViewerViewChangedEventArgs, "ScrollViewerViewChangedEventArgs") \
  V(winrt::Microsoft::UI::Xaml::Controls::TextBoxTextChangingEventArgs, "TextBoxTextChangingEventArgs") \
  V(winrt::Microsoft::UI::Xaml::Controls::UIElementCollection, "UIElementCollection") \
  V(winrt::Microsoft::UI::Xaml::Documents::InlineCollection, "InlineCollection") \
  V(winrt::Microsoft::Web::WebView2::Core::CoreWebView2, "CoreWebView2") \
  V(winrt::Microsoft::Web::WebView2::Core::CoreWebView2Settings, "CoreWebView2Settings") \
  V(winrt::Microsoft::Graphics::Canvas::CanvasDevice, "CanvasDevice") \
  V(winrt::Microsoft::Graphics::Canvas::Geometry::CanvasGeometry, "CanvasGeometry") \
  V(winrt::Microsoft::Graphics::Canvas::Geometry::CanvasPathBuilder, "CanvasPathBuilder") \
  V(winrt::Windows::ApplicationModel::DataTransfer::DataPackage, "DataPackage") \
  V(winrt::Windows::ApplicationModel::DataTransfer::DataPackageView, "DataPackageView") \
  V(winrt::Windows::Management::Deployment::PackageManager, "PackageManager") \
  V(winrt::Windows::Management::Deployment::AddPackageOptions, "AddPackageOptions") \
  V(winrt::Windows::Management::Deployment::DeploymentResult, "DeploymentResult") \
  V(winrt::Windows::UI::ViewManagement::UISettings, "UISettings") \
  V(winrt::Windows::Foundation::Collections::IVector<winrt::Microsoft::UI::Xaml::Input::InputScopeName>, "InputScopeNameVector")

// The runtime class of an object is checked first, as most objects are of a
// bound class. Any other is a subclass that is not bound, such as a `Grid`,
// and is asked for each bound class in turn.
static const char *
bare_win_ui__runtime_class(IInspectable const &object) {
  auto name = get_class_name(object);

#define V(type, js) \
  if (std::wstring_view(name) == name_of<type>()) return js;
  BARE_WIN_UI_RUNTIME_CLASSES(V)
#undef V

#define V(type, js) \
  if (object.try_as<type>() != nullptr) return js;
  BARE_WIN_UI_RUNTIME_CLASSES(V)
#undef V

  return nullptr;
}

static js_value_t *
bare_win_ui_runtime_class(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  IInspectable object;
  if (bare_winrt_read_tag(env, state->registry, argv[0], "tag", &object) < 0) return nullptr;

  const char *name;

  try {
    name = bare_win_ui__runtime_class(object);
  } catch (hresult_error const &error) {
    bare_win_ui__throw(env, error);

    return nullptr;
  }

  js_value_t *result;

  if (name == nullptr) {
    err = js_get_null(env, &result);
    assert(err == 0);
  } else {
    err = js_create_string_utf8(env, reinterpret_cast<const utf8_t *>(name), size_t(-1), &result);
    assert(err == 0);
  }

  return result;
}
