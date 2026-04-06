#include <pebble.h>

static Window *s_window;

static TextLayer *s_time_layer, *s_date_layer, *s_weather_layer,
                 *s_steps_layer, *s_battery_layer;

static BitmapLayer *s_icon_time, *s_icon_date, *s_icon_weather,
                   *s_icon_steps, *s_icon_battery;

static GBitmap *s_bmp_time, *s_bmp_date, *s_bmp_weather,
               *s_bmp_steps, *s_bmp_battery;

static char s_weather_buf[16] = "---°F";
static char s_steps_buf[12]   = "---";
static char s_battery_buf[8]  = "--%";

static void update_battery(BatteryChargeState state) {
  snprintf(s_battery_buf, sizeof(s_battery_buf), "%d%%", state.charge_percent);
  text_layer_set_text(s_battery_layer, s_battery_buf);
}

static void update_steps() {
#if defined(PBL_HEALTH)
  HealthValue steps = health_service_sum_today(HealthMetricStepCount);
  snprintf(s_steps_buf, sizeof(s_steps_buf), "%d", (int)steps);
  text_layer_set_text(s_steps_layer, s_steps_buf);
#endif
}

static void update_time(struct tm *tick_time) {
  static char time_buf[8];
  static char date_buf[12];
  strftime(time_buf, sizeof(time_buf), clock_is_24h_style() ? "%H:%M" : "%I:%M", tick_time);
  strftime(date_buf, sizeof(date_buf), "%b %e", tick_time);
  text_layer_set_text(s_time_layer, time_buf);
  text_layer_set_text(s_date_layer, date_buf);
}

static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  update_time(tick_time);
  update_steps();
}

enum { KEY_TEMPERATURE = 0 };

static void inbox_received(DictionaryIterator *iter, void *ctx) {
  Tuple *t = dict_find(iter, KEY_TEMPERATURE);
  if (t) {
    snprintf(s_weather_buf, sizeof(s_weather_buf), "%s°F", t->value->cstring);
    text_layer_set_text(s_weather_layer, s_weather_buf);
  }
}

static TextLayer* make_text(Layer *root, GRect frame, GFont font) {
  TextLayer *tl = text_layer_create(frame);
  text_layer_set_background_color(tl, GColorClear);
  text_layer_set_text_color(tl, GColorWhite);
  text_layer_set_font(tl, font);
  text_layer_set_text_alignment(tl, GTextAlignmentLeft);
  layer_add_child(root, text_layer_get_layer(tl));
  return tl;
}

static BitmapLayer* make_icon(Layer *root, GRect frame, GBitmap *bmp) {
  BitmapLayer *bl = bitmap_layer_create(frame);
  bitmap_layer_set_bitmap(bl, bmp);
  bitmap_layer_set_compositing_mode(bl, GCompOpSet);
  layer_add_child(root, bitmap_layer_get_layer(bl));
  return bl;
}

static void window_load(Window *window) {
  Layer *root = window_get_root_layer(window);
  window_set_background_color(window, GColorBlack);

  s_bmp_time    = gbitmap_create_with_resource(RESOURCE_ID_ICON_TIME);
  s_bmp_date    = gbitmap_create_with_resource(RESOURCE_ID_ICON_DATE);
  s_bmp_weather = gbitmap_create_with_resource(RESOURCE_ID_ICON_WEATHER);
  s_bmp_steps   = gbitmap_create_with_resource(RESOURCE_ID_ICON_STEPS);
  s_bmp_battery = gbitmap_create_with_resource(RESOURCE_ID_ICON_BATTERY);

  GFont font = fonts_get_system_font(FONT_KEY_GOTHIC_28_BOLD);

  int icon_w      = 18;
  int icon_h      = 18;
  int icon_x      = 4;
  int text_x      = icon_x + icon_w + 6;
  int text_w      = 144 - text_x - 2;
  int row_h       = 30;
  int gap         = 3;
  int y           = 7;
  int icon_y_off  = 6;

  s_icon_time     = make_icon(root, GRect(icon_x, y + icon_y_off,                   icon_w, icon_h), s_bmp_time);
  s_time_layer    = make_text(root, GRect(text_x, y,                                text_w, row_h),  font);

  s_icon_date     = make_icon(root, GRect(icon_x, y + (row_h+gap)   + icon_y_off,   icon_w, icon_h), s_bmp_date);
  s_date_layer    = make_text(root, GRect(text_x, y + (row_h+gap),                  text_w, row_h),  font);

  s_icon_weather  = make_icon(root, GRect(icon_x, y + (row_h+gap)*2 + icon_y_off,   icon_w, icon_h), s_bmp_weather);
  s_weather_layer = make_text(root, GRect(text_x, y + (row_h+gap)*2,                text_w, row_h),  font);

  s_icon_steps    = make_icon(root, GRect(icon_x, y + (row_h+gap)*3 + icon_y_off,   icon_w, icon_h), s_bmp_steps);
  s_steps_layer   = make_text(root, GRect(text_x, y + (row_h+gap)*3,                text_w, row_h),  font);

  s_icon_battery  = make_icon(root, GRect(icon_x, y + (row_h+gap)*4 + icon_y_off,   icon_w, icon_h), s_bmp_battery);
  s_battery_layer = make_text(root, GRect(text_x, y + (row_h+gap)*4,                text_w, row_h),  font);

  time_t now = time(NULL);
  update_time(localtime(&now));
  update_battery(battery_state_service_peek());
  update_steps();

  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  battery_state_service_subscribe(update_battery);
#if defined(PBL_HEALTH)
  health_service_events_subscribe((HealthEventHandler)update_steps, NULL);
#endif
  app_message_open(64, 16);
  app_message_register_inbox_received(inbox_received);
}

static void window_unload(Window *window) {
  text_layer_destroy(s_time_layer);    text_layer_destroy(s_date_layer);
  text_layer_destroy(s_weather_layer); text_layer_destroy(s_steps_layer);
  text_layer_destroy(s_battery_layer);

  bitmap_layer_destroy(s_icon_time);    bitmap_layer_destroy(s_icon_date);
  bitmap_layer_destroy(s_icon_weather); bitmap_layer_destroy(s_icon_steps);
  bitmap_layer_destroy(s_icon_battery);

  gbitmap_destroy(s_bmp_time);    gbitmap_destroy(s_bmp_date);
  gbitmap_destroy(s_bmp_weather); gbitmap_destroy(s_bmp_steps);
  gbitmap_destroy(s_bmp_battery);
}

int main(void) {
  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers){
    .load = window_load, .unload = window_unload
  });
  window_stack_push(s_window, true);
  app_event_loop();
  window_destroy(s_window);
}
