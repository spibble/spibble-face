#include <pebble.h>

static Window *s_main_window;

/* main watchface window for the icon, time, and date */
static Window      *s_main_window;

static TextLayer   *s_time_layer;
static TextLayer   *s_time_shadow_layer;

static TextLayer   *s_date_layer;
static TextLayer   *s_date_shadow_layer;

static BitmapLayer *s_spider_layer;
static GBitmap     *s_spider_bmp;
  
/* watchface window for socials/usernames */
static Window      *s_tags_window;

static TextLayer   *s_socials_layer;
static TextLayer   *s_socials_shadow_layer;

static BitmapLayer *s_social_discord_layer;
static GBitmap     *s_social_discord_bmp;

static BitmapLayer *s_social_telegram_layer;
static GBitmap     *s_social_telegram_bmp;

static BitmapLayer *s_social_bluesky_layer;
static GBitmap     *s_social_bluesky_bmp;

static BitmapLayer *s_social_toyhouse_layer;
static GBitmap     *s_social_toyhouse_bmp;

static TextLayer   *s_discord_layer;
static TextLayer   *s_telegram_layer;
static TextLayer   *s_bluesky_layer;
static TextLayer   *s_toyhouse_layer;

/* watchface window for website linking :) */
static Window      *s_site_window;

static TextLayer   *s_site_layer;
static TextLayer   *s_site_shadow_layer;

static BitmapLayer *s_site_qr_layer;
static GBitmap     *s_site_qr_bmp;

static char        *discord = "spibblest";
static char        *telegram = "spibble";
static char        *bluesky = "spibble.site";
static char        *toyhouse = "spibble";
static char        *website = "spibble.site";

/* image and font resources */
GFont              s_font;
GFont              s_font_small;

/* other globals */
typedef enum {
    MAIN,
    TAGS,
    SITE
} Page;

static Page p = MAIN;

/* helper fns */
static void add_date_time_bar(Layer *window_layer) {
  GRect bounds = layer_get_bounds(window_layer);

  int off = 10;
  
  int time_height = 31;
  int time_width = bounds.size.w / 2 - off;
  int time_x = 67;
  int time_y = bounds.size.h - time_height - 6;
  
  int date_height = 31;
  int date_width = bounds.size.w / 2 - off;
  int date_x = 67;
  int date_y = bounds.size.h - date_height - 6;

  int page_y = date_y;
    
  // Layers for the time and shadow, respectively
  s_time_shadow_layer = text_layer_create(
      GRect(off + 2, time_y + 2, bounds.size.w / 2, 40));
  text_layer_set_background_color(s_time_shadow_layer, GColorClear);
  text_layer_set_text_color(s_time_shadow_layer, GColorFolly);
  text_layer_set_font(s_time_shadow_layer, s_font);
  text_layer_set_text_alignment(s_time_shadow_layer, GTextAlignmentLeft);

  s_time_layer = text_layer_create(
      GRect(off, time_y, bounds.size.w / 2, 40));
  text_layer_set_background_color(s_time_layer, GColorClear);
  text_layer_set_text_color(s_time_layer, GColorBlack);
  text_layer_set_font(s_time_layer, s_font);
  text_layer_set_text_alignment(s_time_layer, GTextAlignmentLeft);
  
  // Layers for the time and shadow, respectively
  s_date_shadow_layer = text_layer_create(
      GRect(bounds.size.w / 2 + 2, date_y + 2, bounds.size.w / 2 - 10, 40));
  text_layer_set_background_color(s_date_shadow_layer, GColorClear);
  text_layer_set_text_color(s_date_shadow_layer, GColorFolly);
  text_layer_set_font(s_date_shadow_layer, s_font);
  text_layer_set_text_alignment(s_date_shadow_layer, GTextAlignmentRight);

  s_date_layer = text_layer_create(
      GRect(bounds.size.w / 2, date_y, bounds.size.w / 2 - 10, 40));
  text_layer_set_background_color(s_date_layer, GColorClear);
  text_layer_set_text_color(s_date_layer, GColorBlack);
  text_layer_set_font(s_date_layer, s_font);
  text_layer_set_text_alignment(s_date_layer, GTextAlignmentRight);

  // Add layers to the Window
  layer_add_child(window_layer, text_layer_get_layer(s_time_shadow_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_time_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_date_shadow_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_date_layer));
}

static void add_social_bar(Layer *window_layer, BitmapLayer** icon_layer, 
                           GBitmap** icon_bmp, uint32_t icon_resource_id, TextLayer** tag_layer, char* tag, int order) {
  int icon_off = 48;
  int height = 30;
  int block_height = 30 + 10;

  *icon_bmp = gbitmap_create_with_resource(icon_resource_id);
  *icon_layer = bitmap_layer_create(GRect(10, 40 + block_height * order, 30, 30));
  bitmap_layer_set_compositing_mode(*icon_layer, GCompOpSet);
  bitmap_layer_set_bitmap(*icon_layer, *icon_bmp);

  *tag_layer = text_layer_create(
      GRect(icon_off, 40 + block_height * order, 160, height)); 
  text_layer_set_background_color(*tag_layer, GColorClear);
  text_layer_set_text_color(*tag_layer, GColorBlack);
  text_layer_set_font(*tag_layer, s_font_small);
  text_layer_set_text_alignment(*tag_layer, GTextAlignmentLeft);
  text_layer_set_text(*tag_layer, tag);

  layer_add_child(window_layer, bitmap_layer_get_layer(*icon_layer));
  layer_add_child(window_layer, text_layer_get_layer(*tag_layer));
}

static void update_time() {
  // Get a tm structure
  time_t temp = time(NULL);
  struct tm *tick_time = localtime(&temp);

  // Write the current hours and minutes into a buffer
  static char s_time_buffer[8];
  strftime(s_time_buffer, sizeof(s_time_buffer), clock_is_24h_style() ?
                                                    "%k:%M" : "%l:%M", tick_time);

  // Display this time on the TextLayer
  text_layer_set_text(s_time_layer, s_time_buffer);
  text_layer_set_text(s_time_shadow_layer, s_time_buffer);

  // Write the current date into a buffer
  static char s_date_buffer[16];
  strftime(s_date_buffer, sizeof(s_date_buffer), "%m/%e", tick_time);
  char *formatted_date = (s_date_buffer[0] == '0') ? &s_date_buffer[1] : s_date_buffer;

  // Display the date
  text_layer_set_text(s_date_layer, formatted_date);
  text_layer_set_text(s_date_shadow_layer, formatted_date);
}

static void update_page() {
  p = (Page)((p + 1) % 3);
  
  window_stack_pop(true);
  if (p == MAIN) { window_stack_push(s_main_window, true); }
  else if (p == TAGS) { window_stack_push(s_tags_window, true); }
  else { window_stack_push(s_site_window, true); }
  
  update_time();
}

// temp (delete)
TextLayer *s_name_layer;
TextLayer *s_name_shadow_layer;


/* handler fns */
static void tick_handler(struct tm *tick_time, TimeUnits units_changed) { update_time(); }

static void tap_handler(AccelAxisType axis, int32_t direction) { update_page(); }

/* window loads and unloads */
static void main_window_load(Window *window) {
  // Get information about the Window
  Layer *window_layer = window_get_root_layer(window);
  
  // Create bitmap layer (change image)
  s_spider_bmp = gbitmap_create_with_resource(RESOURCE_ID_LUMII_BMP);
  s_spider_layer = bitmap_layer_create(GRect(0, 0, 200, 200));
  bitmap_layer_set_compositing_mode(s_spider_layer, GCompOpSet);
  bitmap_layer_set_bitmap(s_spider_layer, s_spider_bmp);
  
  layer_add_child(window_layer, bitmap_layer_get_layer(s_spider_layer));
  
  // temp (delete)
  
  s_name_shadow_layer = text_layer_create(
      GRect(12, 2, 100, 40));
  text_layer_set_background_color(s_name_shadow_layer, GColorClear);
  text_layer_set_text_color(s_name_shadow_layer, GColorFolly);
  text_layer_set_font(s_name_shadow_layer, s_font);
  text_layer_set_text_alignment(s_name_shadow_layer, GTextAlignmentLeft);
  text_layer_set_text(s_name_shadow_layer,"Lumii");
  
  s_name_layer = text_layer_create(
      GRect(10, 0, 100, 40));
  text_layer_set_background_color(s_name_layer, GColorClear);
  text_layer_set_text_color(s_name_layer, GColorBlack);
  text_layer_set_font(s_name_layer, s_font);
  text_layer_set_text_alignment(s_name_layer, GTextAlignmentLeft);
  text_layer_set_text(s_name_layer,"Lumii");
  
  layer_add_child(window_layer, text_layer_get_layer(s_name_shadow_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_name_layer));
  
  
  
  // Add the rest
  add_date_time_bar(window_layer);
}

static void main_window_unload(Window *window) {
  text_layer_destroy(s_time_layer);
  text_layer_destroy(s_time_shadow_layer);
  text_layer_destroy(s_date_layer);
  text_layer_destroy(s_date_shadow_layer);
  
  bitmap_layer_destroy(s_spider_layer);
  gbitmap_destroy(s_spider_bmp);
}

static void tags_window_load(Window *window) {
  // Get information about the Window
  Layer *window_layer = window_get_root_layer(window);
  
  GRect bounds = layer_get_bounds(window_layer);
  int off_x = 0;
  int off_y = 0;
  
  s_socials_shadow_layer = text_layer_create(
      GRect(off_x + 2, off_y + 2, bounds.size.w, 40));
  text_layer_set_background_color(s_socials_shadow_layer, GColorClear);
  text_layer_set_text_color(s_socials_shadow_layer, GColorFolly);
  text_layer_set_font(s_socials_shadow_layer, s_font);
  text_layer_set_text_alignment(s_socials_shadow_layer, GTextAlignmentCenter);
  text_layer_set_text(s_socials_shadow_layer, "socials");

  s_socials_layer = text_layer_create(
      GRect(off_x, off_y, bounds.size.w, 40));
  text_layer_set_background_color(s_socials_layer, GColorClear);
  text_layer_set_text_color(s_socials_layer, GColorBlack);
  text_layer_set_font(s_socials_layer, s_font);
  text_layer_set_text_alignment(s_socials_layer, GTextAlignmentCenter);
  text_layer_set_text(s_socials_layer,"socials");
  
  layer_add_child(window_layer, text_layer_get_layer(s_socials_shadow_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_socials_layer));
  
  add_social_bar(window_layer, &s_social_discord_layer, &s_social_discord_bmp, RESOURCE_ID_DISCORD, &s_discord_layer, discord, 0);
  add_social_bar(window_layer, &s_social_telegram_layer, &s_social_telegram_bmp, RESOURCE_ID_TELEGRAM, &s_telegram_layer, telegram, 1);
  add_social_bar(window_layer, &s_social_bluesky_layer, &s_social_bluesky_bmp, RESOURCE_ID_BLUESKY, &s_bluesky_layer, bluesky, 2);
    add_social_bar(window_layer, &s_social_toyhouse_layer, &s_social_toyhouse_bmp, RESOURCE_ID_TOYHOUSE, &s_toyhouse_layer, toyhouse, 3);
  
  add_date_time_bar(window_layer);
}

static void tags_window_unload(Window *window) {
  bitmap_layer_destroy(s_social_discord_layer);
  gbitmap_destroy(s_social_discord_bmp);
  
  bitmap_layer_destroy(s_social_telegram_layer);
  gbitmap_destroy(s_social_telegram_bmp);
  
  bitmap_layer_destroy(s_social_bluesky_layer);
  gbitmap_destroy(s_social_bluesky_bmp);
  
  bitmap_layer_destroy(s_social_toyhouse_layer);
  gbitmap_destroy(s_social_toyhouse_bmp);
  
  text_layer_destroy(s_socials_layer);
  text_layer_destroy(s_socials_shadow_layer);
  
  text_layer_destroy(s_discord_layer);
  text_layer_destroy(s_telegram_layer);
  text_layer_destroy(s_bluesky_layer);
}

static void site_window_load(Window *window) {
  // Get information about the Window
  Layer *window_layer = window_get_root_layer(window);
  
  GRect bounds = layer_get_bounds(window_layer);
  int off_x = 0;
  int off_y = 0;
  
  s_site_shadow_layer = text_layer_create(
      GRect(off_x + 2, off_y + 2, bounds.size.w, 40));
  text_layer_set_background_color(s_site_shadow_layer, GColorClear);
  text_layer_set_text_color(s_site_shadow_layer, GColorFolly);
  text_layer_set_font(s_site_shadow_layer, s_font);
  text_layer_set_text_alignment(s_site_shadow_layer, GTextAlignmentCenter);
  text_layer_set_text(s_site_shadow_layer, website);

  s_site_layer = text_layer_create(
      GRect(off_x, off_y, bounds.size.w, 40));
  text_layer_set_background_color(s_site_layer, GColorClear);
  text_layer_set_text_color(s_site_layer, GColorBlack);
  text_layer_set_font(s_site_layer, s_font);
  text_layer_set_text_alignment(s_site_layer, GTextAlignmentCenter);
  text_layer_set_text(s_site_layer, website);
  
  s_site_qr_bmp = gbitmap_create_with_resource(RESOURCE_ID_QR_BMP);
  s_site_qr_layer = bitmap_layer_create(GRect(25, 45, 150, 150));
  bitmap_layer_set_compositing_mode(s_site_qr_layer, GCompOpSet);
  bitmap_layer_set_bitmap(s_site_qr_layer, s_site_qr_bmp);
  
  layer_add_child(window_layer, text_layer_get_layer(s_site_shadow_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_site_layer));
  layer_add_child(window_layer, bitmap_layer_get_layer(s_site_qr_layer));  
  
  add_date_time_bar(window_layer);
}

static void site_window_unload(Window *window) {
  text_layer_destroy(s_site_layer);
  text_layer_destroy(s_site_shadow_layer);
  
  bitmap_layer_destroy(s_site_qr_layer);
  gbitmap_destroy(s_site_qr_bmp);
}


static void init() {
  // Load any globally-scoped resources
  s_font = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_GRANDSTANDER_32));
  s_font_small = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_GRANDSTANDER_24));

    
  // Create Window elements and assign to pointers
  s_main_window = window_create();
  s_tags_window = window_create();
  s_site_window = window_create();

  // Set the background color
  window_set_background_color(s_main_window, GColorCeleste);
  window_set_background_color(s_tags_window, GColorBrilliantRose);
  window_set_background_color(s_site_window, GColorIcterine);

  // Set handlers to manage the elements inside the Windows
  window_set_window_handlers(s_main_window, (WindowHandlers) {
    .load = main_window_load,
    .unload = main_window_unload
  });
  
  window_set_window_handlers(s_tags_window, (WindowHandlers) {
    .load = tags_window_load,
    .unload = tags_window_unload
  });
  
  window_set_window_handlers(s_site_window, (WindowHandlers) {
    .load = site_window_load,
    .unload = site_window_unload
  });

  // Show main window on the watch
  window_stack_push(s_main_window, true);

  // Make sure the time is displayed from the start
  update_time();
  
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  accel_tap_service_subscribe(tap_handler);
}

static void deinit() {
  tick_timer_service_unsubscribe();
  accel_tap_service_unsubscribe();
  
  fonts_unload_custom_font(s_font);
  
  window_destroy(s_main_window);
  window_destroy(s_tags_window);
  window_destroy(s_site_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
