#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_FUNCTION(
  bare_win_ui_package_manager_init,
  0,
  result = bare_win_ui__from_object(env, state, PackageManager());
)

BARE_WIN_UI_FUNCTION(
  bare_win_ui_add_package_options_init,
  0,
  result = bare_win_ui__from_object(env, state, AddPackageOptions());
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_add_package_options_force_app_shutdown,
  AddPackageOptions,
  bare_win_ui__from_boolean(env, self.ForceAppShutdown()),
  bool value;
  if (!bare_win_ui__read_bool(env, argv[1], "forceAppShutdown", &value)) return nullptr;

  self.ForceAppShutdown(value);
)

BARE_WIN_UI_PROPERTY(
  bare_win_ui_add_package_options_defer_registration_when_packages_are_in_use,
  AddPackageOptions,
  bare_win_ui__from_boolean(env, self.DeferRegistrationWhenPackagesAreInUse()),
  bool value;
  if (!bare_win_ui__read_bool(env, argv[1], "deferRegistrationWhenPackagesAreInUse", &value)) return nullptr;

  self.DeferRegistrationWhenPackagesAreInUse(value);
)

BARE_WIN_UI_GETTER(
  bare_win_ui_deployment_result_error_text,
  DeploymentResult,
  bare_win_ui__from_string(env, self.ErrorText())
)

BARE_WIN_UI_GETTER(
  bare_win_ui_deployment_result_extended_error_code,
  DeploymentResult,
  bare_win_ui__from_double(env, double(uint32_t(self.ExtendedErrorCode())))
)

BARE_WIN_UI_GETTER(
  bare_win_ui_deployment_result_is_registered,
  DeploymentResult,
  bare_win_ui__from_boolean(env, self.IsRegistered())
)

// A request holds its operation until it completes, as the deployment client
// drops an operation that nobody holds, and then it never completes. Progress can
// arrive after completion, so the request is shared and ignores it by then.
struct bare_win_ui_package_manager_add_t {
  js_env_t *env;
  js_deferred_t *deferred;
  js_ref_t *progress;
  IAsyncOperationWithProgress<DeploymentResult, DeploymentProgress> operation;
};

static void
bare_win_ui_package_manager__on_progress(bare_win_ui_package_manager_add_t *add, DeploymentProgress const &progress) {
  int err;

  auto env = add->env;

  if (add->progress == nullptr || add->operation == nullptr || !bare_win_ui__can_call(env)) return;

  js_handle_scope_t *scope;
  err = js_open_handle_scope(env, &scope);
  assert(err == 0);

  js_value_t *fn;
  err = js_get_reference_value(env, add->progress, &fn);
  assert(err == 0);

  js_value_t *argv[1] = {
    bare_win_ui__from_fields(env, {{"state", double(progress.state)}, {"percentage", double(progress.percentage)}}),
  };

  js_value_t *receiver;
  err = js_get_null(env, &receiver);
  assert(err == 0);

  bare_win_ui__call(env, receiver, fn, 1, argv, nullptr);

  err = js_close_handle_scope(env, scope);
  assert(err == 0);
}

// A failed deployment still has a result, and the reason it failed is there.
static void
bare_win_ui_package_manager__on_completed(bare_win_ui_package_manager_add_t *add, bare_win_ui_state_t *state, AsyncStatus status) {
  int err;

  auto env = add->env;

  auto operation = std::exchange(add->operation, nullptr);

  if (operation == nullptr) return;

  if (add->progress) {
    err = js_delete_reference(env, add->progress);
    assert(err == 0);

    add->progress = nullptr;
  }

  bare_win_ui__settle(env, add->deferred, operation, status, [&](DeploymentResult const &result) {
    if (status == AsyncStatus::Error) throw hresult_error(result.ExtendedErrorCode(), result.ErrorText());

    return bare_win_ui__from_object(env, state, result);
  });
}

BARE_WIN_UI_METHOD(
  bare_win_ui_package_manager_add_package_by_uri_async,
  PackageManager,
  3,
  Uri uri = nullptr;
  if (!bare_win_ui__read_uri(env, argv[1], "packageUri", &uri)) return nullptr;

  AddPackageOptions options = nullptr;
  if (!bare_win_ui__read_object(env, state, argv[2], "options", &options)) return nullptr;

  js_value_type_t type;
  err = js_typeof(env, argv[3], &type);
  assert(err == 0);

  if (type != js_null && type != js_function) {
    err = js_throw_type_error(env, nullptr, "Expected 'progress' to be a function or null");
    assert(err == 0);

    return nullptr;
  }

  DispatcherQueue dispatcher = nullptr;
  if (!bare_win_ui__read_dispatcher(env, &dispatcher)) return nullptr;

  auto add = std::make_shared<bare_win_ui_package_manager_add_t>();

  add->env = env;
  add->progress = nullptr;
  add->operation = self.AddPackageByUriAsync(uri, options);

  err = js_create_promise(env, &add->deferred, &result);
  assert(err == 0);

  if (type == js_function) {
    err = js_create_reference(env, argv[3], 1, &add->progress);
    assert(err == 0);

    add->operation.Progress([=](auto const &, DeploymentProgress const &progress) {
      dispatcher.TryEnqueue([=] {
        bare_win_ui_package_manager__on_progress(add.get(), progress);
      });
    });
  }

  add->operation.Completed([=](auto const &, AsyncStatus status) {
    dispatcher.TryEnqueue([=] {
      bare_win_ui_package_manager__on_completed(add.get(), state, status);
    });
  });
)
