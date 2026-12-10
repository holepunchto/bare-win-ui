#pragma once

#include <assert.h>
#include <js.h>

#include "bridging.h"

BARE_WIN_UI_FUNCTION(
  bare_win_ui_canvas_device_get_shared_device,
  0,
  result = bare_win_ui__from_object(env, state, CanvasDevice::GetSharedDevice());
)

BARE_WIN_UI_FUNCTION(
  bare_win_ui_canvas_device_init,
  1,
  if (argc == 0) {
    result = bare_win_ui__from_object(env, state, CanvasDevice());
  } else {
    bool force_software_renderer;
    if (!bare_win_ui__read_bool(env, argv[0], "forceSoftwareRenderer", &force_software_renderer)) return nullptr;

    result = bare_win_ui__from_object(env, state, CanvasDevice(force_software_renderer));
  }
)

BARE_WIN_UI_FUNCTION(
  bare_win_ui_canvas_path_builder_init,
  1,
  ICanvasResourceCreator resource_creator = nullptr;
  if (!bare_win_ui__read_object(env, state, argv[0], "resourceCreator", &resource_creator)) return nullptr;

  result = bare_win_ui__from_object(env, state, CanvasPathBuilder(resource_creator));
)

static bool
bare_win_ui_canvas_path_builder__read_xy(js_env_t *env, js_value_t **argv, float *x, float *y) {
  return bare_win_ui__read_float(env, argv[1], "x", x) && bare_win_ui__read_float(env, argv[2], "y", y);
}

BARE_WIN_UI_METHOD(
  bare_win_ui_canvas_path_builder_begin_figure,
  CanvasPathBuilder,
  2,
  float x, y;
  if (!bare_win_ui_canvas_path_builder__read_xy(env, argv, &x, &y)) return nullptr;

  self.BeginFigure(x, y);
)

BARE_WIN_UI_METHOD(
  bare_win_ui_canvas_path_builder_add_line,
  CanvasPathBuilder,
  2,
  float x, y;
  if (!bare_win_ui_canvas_path_builder__read_xy(env, argv, &x, &y)) return nullptr;

  self.AddLine(x, y);
)

static bool
bare_win_ui_canvas_path_builder__read_vector(js_env_t *env, js_value_t **argv, const char *x, const char *y, Numerics::float2 *result) {
  return bare_win_ui__read_float(env, argv[0], x, &result->x) && bare_win_ui__read_float(env, argv[1], y, &result->y);
}

BARE_WIN_UI_METHOD(
  bare_win_ui_canvas_path_builder_add_cubic_bezier,
  CanvasPathBuilder,
  6,
  Numerics::float2 control_point1, control_point2, end_point;
  if (!bare_win_ui_canvas_path_builder__read_vector(env, &argv[1], "x1", "y1", &control_point1)) return nullptr;
  if (!bare_win_ui_canvas_path_builder__read_vector(env, &argv[3], "x2", "y2", &control_point2)) return nullptr;
  if (!bare_win_ui_canvas_path_builder__read_vector(env, &argv[5], "x", "y", &end_point)) return nullptr;

  self.AddCubicBezier(control_point1, control_point2, end_point);
)

// `AddArc` has an overload that ends the arc at a point, with seven arguments
// once the point is flattened, and one that sweeps it around a center, with
// six.
BARE_WIN_UI_METHOD(
  bare_win_ui_canvas_path_builder_add_arc,
  CanvasPathBuilder,
  7,
  Numerics::float2 point;
  if (!bare_win_ui_canvas_path_builder__read_vector(env, &argv[1], "x", "y", &point)) return nullptr;

  float radius_x;
  if (!bare_win_ui__read_float(env, argv[3], "radiusX", &radius_x)) return nullptr;

  float radius_y;
  if (!bare_win_ui__read_float(env, argv[4], "radiusY", &radius_y)) return nullptr;

  if (argc == 8) {
    float rotation_angle;
    if (!bare_win_ui__read_float(env, argv[5], "rotationAngle", &rotation_angle)) return nullptr;

    CanvasSweepDirection sweep_direction;
    if (!bare_win_ui__read_enum(env, argv[6], "sweepDirection", &sweep_direction)) return nullptr;

    CanvasArcSize arc_size;
    if (!bare_win_ui__read_enum(env, argv[7], "arcSize", &arc_size)) return nullptr;

    self.AddArc(point, radius_x, radius_y, rotation_angle, sweep_direction, arc_size);
  } else {
    float start_angle;
    if (!bare_win_ui__read_float(env, argv[5], "startAngle", &start_angle)) return nullptr;

    float sweep_angle;
    if (!bare_win_ui__read_float(env, argv[6], "sweepAngle", &sweep_angle)) return nullptr;

    self.AddArc(point, radius_x, radius_y, start_angle, sweep_angle);
  }
)

BARE_WIN_UI_METHOD(
  bare_win_ui_canvas_path_builder_end_figure,
  CanvasPathBuilder,
  1,
  CanvasFigureLoop figure_loop;
  if (!bare_win_ui__read_enum(env, argv[1], "figureLoop", &figure_loop)) return nullptr;

  self.EndFigure(figure_loop);
)
