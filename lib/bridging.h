#pragma once

#include <assert.h>
#include <js.h>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <utf.h>
#include <utility>

#include "windows-app-sdk.h"

#include "registry.h"

// What the addon keeps between calls. It belongs to one instantiation, because
// an addon can be loaded more than once in a process. Bindings reach it through
// their data pointer.
struct bare_win_ui_state_t {
  bare_winrt_registry_t *registry;
};

static void
bare_win_ui__on_state_release(js_env_t *env, void *data, void *finalize_hint) {
  auto state = static_cast<bare_win_ui_state_t *>(data);

  bare_winrt_registry_release(state->registry);

  delete state;
}

static bare_win_ui_state_t *
bare_win_ui_state_create(js_env_t *env, js_value_t *exports) {
  int err;

  auto state = new bare_win_ui_state_t();

  state->registry = bare_winrt_registry_create(env, exports);

  bare_winrt_registry_retain(state->registry);

  err = js_add_finalizer(env, exports, state, bare_win_ui__on_state_release, nullptr, nullptr);
  assert(err == 0);

  return state;
}

static bool
bare_win_ui__read_number(js_env_t *env, js_value_t *value, const char *name) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type == js_number) return true;

  err = js_throw_type_errorf(env, nullptr, "Expected a number for '%s'", name);
  assert(err == 0);

  return false;
}

static bool
bare_win_ui__read_int32(js_env_t *env, js_value_t *value, const char *name, int32_t *result) {
  if (!bare_win_ui__read_number(env, value, name)) return false;

  int err = js_get_value_int32(env, value, result);
  assert(err == 0);

  return true;
}

static bool
bare_win_ui__read_uint32(js_env_t *env, js_value_t *value, const char *name, uint32_t *result) {
  if (!bare_win_ui__read_number(env, value, name)) return false;

  int err = js_get_value_uint32(env, value, result);
  assert(err == 0);

  return true;
}

static bool
bare_win_ui__read_double(js_env_t *env, js_value_t *value, const char *name, double *result) {
  if (!bare_win_ui__read_number(env, value, name)) return false;

  int err = js_get_value_double(env, value, result);
  assert(err == 0);

  return true;
}

static bool
bare_win_ui__read_float(js_env_t *env, js_value_t *value, const char *name, float *result) {
  double n;
  if (!bare_win_ui__read_double(env, value, name, &n)) return false;

  *result = float(n);

  return true;
}

static bool
bare_win_ui__read_byte(js_env_t *env, js_value_t *value, const char *name, uint8_t *result) {
  double n;
  if (!bare_win_ui__read_double(env, value, name, &n)) return false;

  if (!(n >= 0 && n <= 255)) {
    int err = js_throw_range_errorf(env, nullptr, "Expected '%s' to be between 0 and 255", name);
    assert(err == 0);

    return false;
  }

  *result = uint8_t(n);

  return true;
}

static bool
bare_win_ui__read_string(js_env_t *env, js_value_t *value, const char *name, hstring *result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type != js_string) {
    err = js_throw_type_errorf(env, nullptr, "Expected a string for '%s'", name);
    assert(err == 0);

    return false;
  }

  size_t len;
  err = js_get_value_string_utf16le(env, value, nullptr, 0, &len);
  assert(err == 0);

  std::wstring data(len, L'\0');

  err = js_get_value_string_utf16le(env, value, reinterpret_cast<utf16_t *>(data.data()), len, nullptr);
  assert(err == 0);

  *result = hstring(data);

  return true;
}

static bool
bare_win_ui__read_bool(js_env_t *env, js_value_t *value, const char *name, bool *result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type != js_boolean) {
    err = js_throw_type_errorf(env, nullptr, "Expected a boolean for '%s'", name);
    assert(err == 0);

    return false;
  }

  err = js_get_value_bool(env, value, result);
  assert(err == 0);

  return true;
}

static bool
bare_win_ui__read_bigint(js_env_t *env, js_value_t *value, const char *name, uint64_t *result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type != js_bigint) {
    err = js_throw_type_errorf(env, nullptr, "Expected a bigint for '%s'", name);
    assert(err == 0);

    return false;
  }

  bool lossless;
  err = js_get_value_bigint_uint64(env, value, result, &lossless);
  assert(err == 0);

  if (!lossless) {
    err = js_throw_range_errorf(env, nullptr, "Expected '%s' to fit in 64 bits", name);
    assert(err == 0);

    return false;
  }

  return true;
}

template <typename T>
static bool
bare_win_ui__read_nullable(js_env_t *env, bare_win_ui_state_t *state, js_value_t *value, const char *name, T *result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type == js_null) {
    *result = nullptr;

    return true;
  }

  return bare_winrt_read_type<T>(env, state->registry, value, name, result) == 0;
}

// A WinRT method that takes an `IReference` takes a value the caller may leave
// unchanged, which is what `null` means here.
template <typename T>
static bool
bare_win_ui__read_optional(js_env_t *env, js_value_t *value, const char *name, IReference<T> *result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type == js_null) {
    *result = nullptr;

    return true;
  }

  double number;
  if (!bare_win_ui__read_double(env, value, name, &number)) return false;

  *result = static_cast<T>(number);

  return true;
}

static js_value_t *
bare_win_ui__from_object(js_env_t *env, bare_win_ui_state_t *state, IInspectable const &object) {
  int err;

  js_value_t *result;

  if (object == nullptr) {
    err = js_get_null(env, &result);
    assert(err == 0);
  } else {
    err = js_create_uint32(env, bare_winrt_tag(state->registry, object), &result);
    assert(err == 0);
  }

  return result;
}

static js_value_t *
bare_win_ui__from_string(js_env_t *env, hstring const &string) {
  int err;

  js_value_t *result;
  err = js_create_string_utf16le(env, reinterpret_cast<const utf16_t *>(string.data()), string.size(), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_win_ui__from_double(js_env_t *env, double value) {
  int err;

  js_value_t *result;
  err = js_create_double(env, value, &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_win_ui__from_point(js_env_t *env, double x, double y) {
  int err;

  js_value_t *result;
  err = js_create_object(env, &result);
  assert(err == 0);

  err = js_set_named_property(env, result, "x", bare_win_ui__from_double(env, x));
  assert(err == 0);

  err = js_set_named_property(env, result, "y", bare_win_ui__from_double(env, y));
  assert(err == 0);

  return result;
}

static js_value_t *
bare_win_ui__from_boolean(js_env_t *env, bool value) {
  int err;

  js_value_t *result;
  err = js_get_boolean(env, value, &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_win_ui__from_int32(js_env_t *env, int32_t value) {
  int err;

  js_value_t *result;
  err = js_create_int32(env, value, &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_win_ui__from_fields(js_env_t *env, std::initializer_list<std::pair<const char *, double>> fields) {
  int err;

  js_value_t *result;
  err = js_create_object(env, &result);
  assert(err == 0);

  for (auto const &[name, n] : fields) {
    err = js_set_named_property(env, result, name, bare_win_ui__from_double(env, n));
    assert(err == 0);
  }

  return result;
}

static js_value_t *
bare_win_ui__from_rect(js_env_t *env, Rect const &rect) {
  return bare_win_ui__from_fields(env, {{"x", rect.X}, {"y", rect.Y}, {"width", rect.Width}, {"height", rect.Height}});
}

static js_value_t *
bare_win_ui__from_float2(js_env_t *env, Numerics::float2 const &vector) {
  return bare_win_ui__from_fields(env, {{"x", vector.x}, {"y", vector.y}});
}

static js_value_t *
bare_win_ui__from_float3(js_env_t *env, Numerics::float3 const &vector) {
  return bare_win_ui__from_fields(env, {{"x", vector.x}, {"y", vector.y}, {"z", vector.z}});
}

static js_value_t *
bare_win_ui__from_color(js_env_t *env, winrt::Windows::UI::Color const &color) {
  return bare_win_ui__from_fields(env, {{"a", color.A}, {"r", color.R}, {"g", color.G}, {"b", color.B}});
}

static js_value_t *
bare_win_ui__from_error(js_env_t *env, int32_t code, hstring const &message) {
  int err;

  js_value_t *result;
  err = js_create_error(env, nullptr, bare_win_ui__from_string(env, message), &result);
  assert(err == 0);

  js_value_t *value;
  err = js_create_uint32(env, uint32_t(code), &value);
  assert(err == 0);

  err = js_set_named_property(env, result, "code", value);
  assert(err == 0);

  return result;
}

// An exception unwinding into the JS engine terminates the process.
static void
bare_win_ui__throw(js_env_t *env, hresult_error const &error) {
  int err = js_throw(env, bare_win_ui__from_error(env, error.code(), error.message()));
  assert(err == 0);
}

// How an async operation ended, read as `co_await` reads it, so a failure
// carries the error that WinRT gave it.
struct bare_win_ui_outcome_t {
  int32_t code = 0;
  hstring message;
};

template <typename T, typename F = std::nullptr_t>
static bare_win_ui_outcome_t
bare_win_ui__outcome(T const &operation, AsyncStatus status, F &&read = nullptr) {
  bare_win_ui_outcome_t outcome;

  try {
    if (status == AsyncStatus::Canceled) throw hresult_canceled();

    if constexpr (std::is_void_v<decltype(operation.GetResults())>) {
      operation.GetResults();
    } else {
      read(operation.GetResults());
    }

    if (status == AsyncStatus::Error) throw hresult_error(operation.ErrorCode());
  } catch (hresult_error const &error) {
    outcome.code = error.code();
    outcome.message = error.message();
  }

  return outcome;
}

static js_value_t *
bare_win_ui__from_outcome(js_env_t *env, bare_win_ui_outcome_t const &outcome) {
  int err;

  js_value_t *result;

  if (outcome.code == 0) {
    err = js_get_null(env, &result);
    assert(err == 0);
  } else {
    result = bare_win_ui__from_error(env, outcome.code, outcome.message);
  }

  return result;
}

// JavaScript cannot be called while an exception is pending, as that exception
// belongs to the call that is still running.
static bool
bare_win_ui__can_call(js_env_t *env) {
  bool pending;
  int err = js_is_exception_pending(env, &pending);
  assert(err == 0);

  return !pending;
}

// A listener or a callback cannot throw into WinRT, so what it throws is
// reported as an uncaught exception. When the call came from the message loop,
// libjs has reported it already.
static bool
bare_win_ui__call(js_env_t *env, js_value_t *receiver, js_value_t *fn, size_t argc, js_value_t *const *argv, js_value_t **result) {
  int err = js_call_function(env, receiver, fn, argc, argv, result);

  if (err == js_pending_exception) {
    js_value_t *error;
    err = js_get_and_clear_last_exception(env, &error);
    assert(err == 0);

    err = js_fatal_exception(env, error);
    assert(err == 0);

    return false;
  }

  return err == 0;
}

// Call the method `name` of the wrapper in `ctx`, if it is still alive.
static bool
bare_win_ui__emit(js_env_t *env, js_ref_t *ctx, const char *name, size_t argc, js_value_t *const *argv, js_value_t **result = nullptr) {
  int err;

  if (!bare_win_ui__can_call(env)) return false;

  js_value_t *receiver;
  err = js_get_reference_value(env, ctx, &receiver);
  assert(err == 0);

  if (receiver == nullptr) return false;

  js_value_t *fn;
  err = js_get_named_property(env, receiver, name, &fn);
  assert(err == 0);

  return bare_win_ui__call(env, receiver, fn, argc, argv, result);
}

// A `float4x4` crosses as sixteen numbers, in the order CSS uses for
// `matrix3d()`.
#define BARE_WIN_UI_TRANSFORM(V) \
  V(0, m11) V(1, m12) V(2, m13) V(3, m14) \
  V(4, m21) V(5, m22) V(6, m23) V(7, m24) \
  V(8, m31) V(9, m32) V(10, m33) V(11, m34) \
  V(12, m41) V(13, m42) V(14, m43) V(15, m44)

// A binding of a method or a property of a `type`, called with the tag of the
// object and `n` arguments. The body reads `self` and `argv`, and sets `result`
// to what it returns, if anything.
#define BARE_WIN_UI_METHOD(name, type, n, ...) \
  static js_value_t * \
  name(js_env_t *env, js_callback_info_t *info) { \
    int err; \
\
    size_t argc = (n) + 1; \
    js_value_t *argv[(n) + 1]; \
\
    bare_win_ui_state_t *state; \
    err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state); \
    assert(err == 0); \
\
    (void) argc; \
\
    type self = nullptr; \
    if (bare_winrt_read_type(env, state->registry, argv[0], "handle", &self) < 0) return nullptr; \
\
    js_value_t *result = nullptr; \
\
    try { \
      __VA_ARGS__ \
    } catch (hresult_error const &error) { \
      bare_win_ui__throw(env, error); \
\
      return nullptr; \
    } \
\
    return result; \
  }

// A property that is read when called with the tag alone, and written when
// called with a value too.
#define BARE_WIN_UI_PROPERTY(name, type, get, ...) \
  BARE_WIN_UI_METHOD(name, type, 1, if (argc == 1) { result = get; } else { __VA_ARGS__ })

#define BARE_WIN_UI_GETTER(name, type, get) \
  BARE_WIN_UI_METHOD(name, type, 0, result = get;)

// A binding of a static method or property, or of a constructor.
#define BARE_WIN_UI_FUNCTION(name, n, ...) \
  static js_value_t * \
  name(js_env_t *env, js_callback_info_t *info) { \
    int err; \
\
    size_t argc = (n); \
    js_value_t *argv[(n) > 0 ? (n) : 1]; \
\
    bare_win_ui_state_t *state; \
    err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state); \
    assert(err == 0); \
\
    (void) argc; \
\
    js_value_t *result = nullptr; \
\
    try { \
      __VA_ARGS__ \
    } catch (hresult_error const &error) { \
      bare_win_ui__throw(env, error); \
\
      return nullptr; \
    } \
\
    return result; \
  }

static js_value_t *
bare_win_ui__from_uint32(js_env_t *env, uint32_t value) {
  int err;

  js_value_t *result;
  err = js_create_uint32(env, value, &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_win_ui__from_null(js_env_t *env) {
  int err;

  js_value_t *result;
  err = js_get_null(env, &result);
  assert(err == 0);

  return result;
}

template <typename T>
static bool
bare_win_ui__read_object(js_env_t *env, bare_win_ui_state_t *state, js_value_t *value, const char *name, T *result) {
  return bare_winrt_read_type<T>(env, state->registry, value, name, result) == 0;
}

template <typename T>
static bool
bare_win_ui__read_enum(js_env_t *env, js_value_t *value, const char *name, T *result) {
  int64_t n;

  if (!bare_win_ui__read_number(env, value, name)) return false;

  int err = js_get_value_int64(env, value, &n);
  assert(err == 0);

  *result = static_cast<T>(n);

  return true;
}

// A struct is read from a plain object, and every field must be given.
static bool
bare_win_ui__read_field(js_env_t *env, js_value_t *object, const char *name, const char *field, double *result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, object, &type);
  assert(err == 0);

  if (type != js_object) {
    err = js_throw_type_errorf(env, nullptr, "Expected an object for '%s'", name);
    assert(err == 0);

    return false;
  }

  js_value_t *value;
  err = js_get_named_property(env, object, field, &value);
  if (err < 0) return false;

  return bare_win_ui__read_double(env, value, field, result);
}

template <typename... F>
static bool
bare_win_ui__read_fields(js_env_t *env, js_value_t *object, const char *name, std::pair<const char *, F *>... fields) {
  double n;

  return ((bare_win_ui__read_field(env, object, name, fields.first, &n) && (*fields.second = static_cast<F>(n), true)) && ...);
}

#define BARE_WIN_UI_FIELD(object, field) std::pair{#field, &(object).field}

static bool
bare_win_ui__read_point(js_env_t *env, js_value_t *value, const char *name, Point *result) {
  return bare_win_ui__read_fields(env, value, name, std::pair{"x", &result->X}, std::pair{"y", &result->Y});
}

static bool
bare_win_ui__read_size(js_env_t *env, js_value_t *value, const char *name, Size *result) {
  return bare_win_ui__read_fields(env, value, name, std::pair{"width", &result->Width}, std::pair{"height", &result->Height});
}

static bool
bare_win_ui__read_float2(js_env_t *env, js_value_t *value, const char *name, Numerics::float2 *result) {
  return bare_win_ui__read_fields(env, value, name, BARE_WIN_UI_FIELD(*result, x), BARE_WIN_UI_FIELD(*result, y));
}

static bool
bare_win_ui__read_float3(js_env_t *env, js_value_t *value, const char *name, Numerics::float3 *result) {
  return bare_win_ui__read_fields(env, value, name, BARE_WIN_UI_FIELD(*result, x), BARE_WIN_UI_FIELD(*result, y), BARE_WIN_UI_FIELD(*result, z));
}

static bool
bare_win_ui__read_thickness(js_env_t *env, js_value_t *value, const char *name, Thickness *result) {
  return bare_win_ui__read_fields(env, value, name, std::pair{"left", &result->Left}, std::pair{"top", &result->Top}, std::pair{"right", &result->Right}, std::pair{"bottom", &result->Bottom});
}

static bool
bare_win_ui__read_corner_radius(js_env_t *env, js_value_t *value, const char *name, CornerRadius *result) {
  return bare_win_ui__read_fields(env, value, name, std::pair{"topLeft", &result->TopLeft}, std::pair{"topRight", &result->TopRight}, std::pair{"bottomRight", &result->BottomRight}, std::pair{"bottomLeft", &result->BottomLeft});
}

static bool
bare_win_ui__read_color(js_env_t *env, js_value_t *value, const char *name, winrt::Windows::UI::Color *result) {
  double a, r, g, b;

  if (!bare_win_ui__read_fields(env, value, name, std::pair{"a", &a}, std::pair{"r", &r}, std::pair{"g", &g}, std::pair{"b", &b})) return false;

  for (auto component : {a, r, g, b}) {
    if (!(component >= 0 && component <= 255)) {
      int err = js_throw_range_errorf(env, nullptr, "Expected the components of '%s' to be between 0 and 255", name);
      assert(err == 0);

      return false;
    }
  }

  *result = {uint8_t(a), uint8_t(r), uint8_t(g), uint8_t(b)};

  return true;
}

static bool
bare_win_ui__read_matrix(js_env_t *env, js_value_t *value, const char *name, Numerics::float4x4 *result) {
  double n;

#define V(index, field) \
  if (!bare_win_ui__read_field(env, value, name, #field, &n)) return false; \
  result->field = float(n);
  BARE_WIN_UI_TRANSFORM(V)
#undef V

  return true;
}

static js_value_t *
bare_win_ui__from_size(js_env_t *env, Size const &size) {
  return bare_win_ui__from_fields(env, {{"width", size.Width}, {"height", size.Height}});
}

static js_value_t *
bare_win_ui__from_thickness(js_env_t *env, Thickness const &value) {
  return bare_win_ui__from_fields(env, {{"left", value.Left}, {"top", value.Top}, {"right", value.Right}, {"bottom", value.Bottom}});
}

static js_value_t *
bare_win_ui__from_corner_radius(js_env_t *env, CornerRadius const &value) {
  return bare_win_ui__from_fields(env, {{"topLeft", value.TopLeft}, {"topRight", value.TopRight}, {"bottomRight", value.BottomRight}, {"bottomLeft", value.BottomLeft}});
}

static js_value_t *
bare_win_ui__from_matrix(js_env_t *env, Numerics::float4x4 const &matrix) {
#define V(index, field) {#field, matrix.field},
  return bare_win_ui__from_fields(env, {BARE_WIN_UI_TRANSFORM(V)});
#undef V
}

// A value typed as `Object` is a string, a number, a boolean, `null`, or an
// object. An object crosses as an array holding its tag, so it is not mistaken
// for a number.
static bool
bare_win_ui__read_inspectable(js_env_t *env, bare_win_ui_state_t *state, js_value_t *value, const char *name, IInspectable *result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  switch (type) {
  case js_null:
    *result = nullptr;

    return true;

  case js_string: {
    hstring string;
    if (!bare_win_ui__read_string(env, value, name, &string)) return false;

    *result = box_value(string);

    return true;
  }

  case js_number: {
    double number;
    if (!bare_win_ui__read_double(env, value, name, &number)) return false;

    *result = box_value(number);

    return true;
  }

  case js_boolean: {
    bool boolean;
    if (!bare_win_ui__read_bool(env, value, name, &boolean)) return false;

    *result = box_value(boolean);

    return true;
  }

  case js_object: {
    bool is_array;
    err = js_is_array(env, value, &is_array);
    assert(err == 0);

    if (!is_array) break;

    js_value_t *tag;
    err = js_get_element(env, value, 0, &tag);
    assert(err == 0);

    return bare_winrt_read_tag(env, state->registry, tag, name, result) == 0;
  }

  default:
    break;
  }

  err = js_throw_type_errorf(env, nullptr, "Expected an object, a string, a number, a boolean or null for '%s'", name);
  assert(err == 0);

  return false;
}

static js_value_t *
bare_win_ui__from_inspectable(js_env_t *env, bare_win_ui_state_t *state, IInspectable const &object) {
  int err;

  if (object == nullptr) return bare_win_ui__from_null(env);

  if (auto value = object.try_as<IPropertyValue>()) {
    switch (value.Type()) {
    case PropertyType::String:
      return bare_win_ui__from_string(env, value.GetString());
    case PropertyType::Boolean:
      return bare_win_ui__from_boolean(env, value.GetBoolean());
    case PropertyType::Double:
      return bare_win_ui__from_double(env, value.GetDouble());
    case PropertyType::Single:
      return bare_win_ui__from_double(env, value.GetSingle());
    case PropertyType::UInt8:
      return bare_win_ui__from_double(env, value.GetUInt8());
    case PropertyType::Int16:
      return bare_win_ui__from_double(env, value.GetInt16());
    case PropertyType::UInt16:
      return bare_win_ui__from_double(env, value.GetUInt16());
    case PropertyType::Int32:
      return bare_win_ui__from_double(env, value.GetInt32());
    case PropertyType::UInt32:
      return bare_win_ui__from_double(env, value.GetUInt32());
    case PropertyType::Int64:
      return bare_win_ui__from_double(env, double(value.GetInt64()));
    case PropertyType::UInt64:
      return bare_win_ui__from_double(env, double(value.GetUInt64()));
    default:
      break;
    }
  }

  js_value_t *result;
  err = js_create_array_with_length(env, 1, &result);
  assert(err == 0);

  err = js_set_element(env, result, 0, bare_win_ui__from_object(env, state, object));
  assert(err == 0);

  return result;
}

// A `Uri` is given as a string, which WinRT parses, and read back as one, which
// JavaScript turns into a `URL`.
static bool
bare_win_ui__read_uri(js_env_t *env, js_value_t *value, const char *name, Uri *result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type == js_null) {
    *result = nullptr;

    return true;
  }

  hstring string;
  if (!bare_win_ui__read_string(env, value, name, &string)) return false;

  *result = Uri(string);

  return true;
}

static js_value_t *
bare_win_ui__from_uri(js_env_t *env, Uri const &uri) {
  if (uri == nullptr) return bare_win_ui__from_null(env);

  return bare_win_ui__from_string(env, uri.AbsoluteUri());
}

// Settle `deferred` with how `operation` ended, as `co_await` reads it. The
// result is read with `read`, on the thread that runs JavaScript.
template <typename T, typename R>
static void
bare_win_ui__settle(js_env_t *env, js_deferred_t *deferred, T const &operation, AsyncStatus status, R &&read) {
  int err;

  js_handle_scope_t *scope;
  err = js_open_handle_scope(env, &scope);
  assert(err == 0);

  js_value_t *value = nullptr;

  bare_win_ui_outcome_t outcome;

  if constexpr (std::is_void_v<decltype(operation.GetResults())>) {
    outcome = bare_win_ui__outcome(operation, status);
  } else {
    outcome = bare_win_ui__outcome(operation, status, [&](auto const &result) {
      value = read(result);
    });
  }

  if (outcome.code == 0) {
    if (value == nullptr) {
      err = js_get_undefined(env, &value);
      assert(err == 0);
    }

    err = js_resolve_deferred(env, deferred, value);
  } else {
    err = js_reject_deferred(env, deferred, bare_win_ui__from_error(env, outcome.code, outcome.message));
  }

  (void) err;

  err = js_close_handle_scope(env, scope);
  assert(err == 0);
}

// A completion is sent back through the dispatcher queue of the thread that
// runs JavaScript, which a thread only has while it runs an application.
static bool
bare_win_ui__read_dispatcher(js_env_t *env, DispatcherQueue *result) {
  *result = DispatcherQueue::GetForCurrentThread();

  if (*result != nullptr) return true;

  int err = js_throw_error(env, nullptr, "The current thread has no dispatcher queue");
  assert(err == 0);

  return false;
}

// Return a promise for the operation that `start` starts. Its completion can
// run on another thread, so it is sent back to the thread that runs JavaScript.
// The operation is held until then, as some operations that nobody holds never
// complete.
template <typename S, typename R>
static js_value_t *
bare_win_ui__promise(js_env_t *env, S &&start, R read) {
  int err;

  using T = decltype(start());

  DispatcherQueue dispatcher = nullptr;
  if (!bare_win_ui__read_dispatcher(env, &dispatcher)) return nullptr;

  T operation = start();

  js_deferred_t *deferred;
  js_value_t *promise;
  err = js_create_promise(env, &deferred, &promise);
  assert(err == 0);

  auto held = std::make_shared<T>(operation);

  try {
    operation.Completed([=](T const &operation, AsyncStatus status) {
      dispatcher.TryEnqueue([=] {
        bare_win_ui__settle(env, deferred, operation, status, read);

        *held = nullptr;
      });
    });
  } catch (hresult_error const &error) {
    js_value_t *reason = bare_win_ui__from_error(env, error.code(), error.message());

    err = js_reject_deferred(env, deferred, reason);
    assert(err == 0);
  }

  return promise;
}

// What an object listens to. A listener is added when JavaScript starts
// listening to an event, and removed when it stops.
struct bare_win_ui_events_t {
  js_env_t *env;
  bare_win_ui_state_t *state;
  js_ref_t *ctx;

  std::unordered_map<std::string, std::shared_ptr<void>> listeners;
};

static void
bare_win_ui__on_events_finalize(js_env_t *env, void *data, void *finalize_hint) {
  int err;

  auto events = reinterpret_cast<bare_win_ui_events_t *>(data);

  err = js_delete_reference(env, events->ctx);
  assert(err == 0);

  delete events;
}

static js_value_t *
bare_win_ui_events(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_win_ui_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  auto events = new bare_win_ui_events_t();

  events->env = env;
  events->state = state;

  err = js_create_reference(env, argv[0], 0, &events->ctx);
  assert(err == 0);

  js_value_t *result;
  err = js_create_external(env, events, bare_win_ui__on_events_finalize, nullptr, &result);
  assert(err == 0);

  return result;
}

// Emit `name` with the event args on the wrapper, if it is still alive. The
// args are only given a tag once there is a wrapper to claim it.
static void
bare_win_ui__dispatch(bare_win_ui_events_t *events, const char *name, IInspectable const &args) {
  int err;

  auto env = events->env;

  if (!bare_win_ui__can_call(env)) return;

  js_handle_scope_t *scope;
  err = js_open_handle_scope(env, &scope);
  assert(err == 0);

  js_value_t *receiver;
  err = js_get_reference_value(env, events->ctx, &receiver);
  assert(err == 0);

  if (receiver != nullptr) {
    js_value_t *fn;
    err = js_get_named_property(env, receiver, "_onevent", &fn);
    assert(err == 0);

    js_value_t *argv[2];

    err = js_create_string_utf8(env, reinterpret_cast<const utf8_t *>(name), size_t(-1), &argv[0]);
    assert(err == 0);

    argv[1] = bare_win_ui__from_object(env, events->state, args);

    bare_win_ui__call(env, receiver, fn, 2, argv, nullptr);
  }

  err = js_close_handle_scope(env, scope);
  assert(err == 0);
}

// A revoker removes its listener when it is destroyed.
template <typename R>
static std::shared_ptr<void>
bare_win_ui__keep(R &&revoker) {
  return std::make_shared<std::decay_t<R>>(std::move(revoker));
}

// The events of a `type`, called with the tag of the object, what it listens
// to, the name of the event, and whether to listen to it. The body lists the
// events with `BARE_WIN_UI_EVENT()`.
#define BARE_WIN_UI_EVENTS(fn, type, ...) \
  BARE_WIN_UI_METHOD(fn, type, 3, { \
    bare_win_ui_events_t *events; \
    err = js_get_value_external(env, argv[1], (void **) &events); \
    assert(err == 0); \
\
    hstring hname; \
    if (!bare_win_ui__read_string(env, argv[2], "name", &hname)) return nullptr; \
\
    auto name = to_string(hname); \
\
    bool on; \
    if (!bare_win_ui__read_bool(env, argv[3], "on", &on)) return nullptr; \
\
    __VA_ARGS__ \
\
    err = js_throw_errorf(env, nullptr, "Unknown event '%s'", name.c_str()); \
    assert(err == 0); \
\
    return nullptr; \
  })

#define BARE_WIN_UI_EVENT(event, js) \
  if (name == js) { \
    if (!on) events->listeners.erase(name); \
    else if (events->listeners.count(name) == 0) { \
      events->listeners.emplace(name, bare_win_ui__keep(self.event(auto_revoke, [events](auto const &, auto const &args) { bare_win_ui__dispatch(events, js, args); }))); \
    } \
\
    return nullptr; \
  }

// An object without weak references, such as an `AppWindow`, cannot be given a
// revoker, so its listener holds the object and is removed by its token.
#define BARE_WIN_UI_TOKEN_EVENT(event, js) \
  if (name == js) { \
    if (!on) events->listeners.erase(name); \
    else if (events->listeners.count(name) == 0) { \
      auto token = self.event([events](auto const &, auto const &args) { bare_win_ui__dispatch(events, js, args); }); \
      events->listeners.emplace(name, std::shared_ptr<void>(nullptr, [self, token](void *) { self.event(token); })); \
    } \
\
    return nullptr; \
  }

// The fast path of a typed function throws as its slow path does, inside a
// handle scope of its own.
template <typename F>
static void
bare_win_ui__throw_typed(js_typed_callback_info_t *info, F &&fn) {
  int err;

  js_env_t *env;
  err = js_get_typed_callback_info(info, &env, nullptr);
  assert(err == 0);

  js_handle_scope_t *scope;
  err = js_open_handle_scope(env, &scope);
  assert(err == 0);

  fn(env);

  err = js_close_handle_scope(env, scope);
  assert(err == 0);
}

template <typename T>
static bool
bare_win_ui__read_typed(js_typed_callback_info_t *info, bare_win_ui_state_t *state, uint32_t tag, T *result) {
  auto object = bare_winrt_object(state->registry, tag);

  if (object != nullptr) *result = object.try_as<T>();

  if (*result != nullptr) return true;

  bare_win_ui__throw_typed(info, [&](js_env_t *env) {
    int err;

    if (object == nullptr) {
      err = js_throw_errorf(env, nullptr, "Unknown tag %u", tag);
    } else {
      auto expected = to_string(name_of<T>());
      auto actual = to_string(get_class_name(object));

      err = js_throw_type_errorf(env, nullptr, "Expected 'handle' to be a %s, not a %s", expected.c_str(), actual.c_str());
    }

    assert(err == 0);
  });

  return false;
}

static void
bare_win_ui__throw_typed_error(js_typed_callback_info_t *info, hresult_error const &error) {
  bare_win_ui__throw_typed(info, [&](js_env_t *env) {
    bare_win_ui__throw(env, error);
  });
}

// A typed binding of a setter of a `type` that takes a number, which throws as
// the slow path does.
#define BARE_WIN_UI_TYPED_SETTER(fn, type, ...) \
  static void \
  fn(js_value_t *receiver, uint32_t tag, double value, js_typed_callback_info_t *info) { \
    int err; \
\
    bare_win_ui_state_t *state; \
    err = js_get_typed_callback_info(info, nullptr, (void **) &state); \
    assert(err == 0); \
\
    type self = nullptr; \
    if (!bare_win_ui__read_typed(info, state, tag, &self)) return; \
\
    try { \
      __VA_ARGS__ \
    } catch (hresult_error const &error) { \
      bare_win_ui__throw_typed_error(info, error); \
    } \
  }

// An enum is an object of its values, under the name of its type without the
// namespace.
static void
bare_win_ui__enum(js_env_t *env, js_value_t *exports, const char *type, const char *member, double value) {
  int err;

  std::string_view name(type);

  auto separator = name.rfind("::");

  if (separator != std::string_view::npos) name = name.substr(separator + 2);

  std::string key(name);

  bool exists;
  err = js_has_named_property(env, exports, key.c_str(), &exists);
  assert(err == 0);

  js_value_t *object;

  if (exists) {
    err = js_get_named_property(env, exports, key.c_str(), &object);
    assert(err == 0);
  } else {
    err = js_create_object(env, &object);
    assert(err == 0);

    err = js_set_named_property(env, exports, key.c_str(), object);
    assert(err == 0);
  }

  err = js_set_named_property(env, object, member, bare_win_ui__from_double(env, value));
  assert(err == 0);
}

#define BARE_WIN_UI_ENUM(type, member) \
  bare_win_ui__enum(env, enums, #type, #member, double(type::member));
