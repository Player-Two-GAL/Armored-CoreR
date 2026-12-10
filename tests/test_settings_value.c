#include <limits.h>
#include <stdio.h>
#include "../src/platform/sdl3/settings_value.h"

static int fails, checks;
#define CHECK(c) do { ++checks; if (!(c)) { printf("FAIL %d: %s\n", __LINE__, #c); ++fails; } } while (0)
int main(void) {
    CHECK(settings_value(NULL, "auto_save", 1, 0, 1) == 1);
    CHECK(settings_value("", "auto_save", 1, 0, 1) == 1);
    CHECK(settings_value("auto_save = 0 # disabled\n", "auto_save", 1, 0, 1) == 0);
    CHECK(settings_value("auto_save=1\r\n", "auto_save", 0, 0, 1) == 1);
    CHECK(settings_value("\t auto_save \t=\t0\r\n", "auto_save", 1, 0, 1) == 0);
    CHECK(settings_value("auto_save = false\n", "auto_save", 1, 0, 1) == 1);
    CHECK(settings_value("auto_save = \n0\n", "auto_save", 1, 0, 1) == 1);
    CHECK(settings_value("auto_save 0\n", "auto_save", 1, 0, 1) == 1);
    CHECK(settings_value("auto_save == 0\n", "auto_save", 1, 0, 1) == 1);
    CHECK(settings_value("auto_save = -0\n", "auto_save", 1, 0, 1) == 1);
    CHECK(settings_value("auto_save = 0x0\n", "auto_save", 1, 0, 1) == 1);
    CHECK(settings_value("auto_save = 0junk\n", "auto_save", 1, 0, 1) == 1);
    CHECK(settings_value("auto_save = 0 1\n", "auto_save", 1, 0, 1) == 1);
    CHECK(settings_value("auto_save=0\nauto_save=0\n", "auto_save", 1, 0, 1) == 1);
    CHECK(settings_value("auto_save=0\nauto_save=\n", "auto_save", 1, 0, 1) == 1);
    CHECK(settings_value("auto_save_extra=0\nauto_save=0", "auto_save", 1, 0, 1) == 0);
    CHECK(settings_value("# auto_save=0\n", "auto_save", 1, 0, 1) == 1);
    CHECK(settings_value("fight_volume=999999999999999999999\n", "fight_volume", 7, 0, 10) == 7);
    CHECK(settings_value("fight_volume=11\n", "fight_volume", 7, 0, 10) == 7);
    CHECK(settings_value("fight_volume=10 # max", "fight_volume", 7, 0, 10) == 10);
    CHECK(settings_value("fight_volume=0", "fight_volume", 7, 0, 10) == 0);
    CHECK(settings_value("window_size=0", "window_size", 1, 1, 4) == 1);
    CHECK(settings_value("maps_as_on_disc = nope\n", "maps_as_on_disc", 1, 0, 1) == 1);
    CHECK(settings_value("hud_color = 99\n", "hud_color", 0, 0, 5) == 0);
    CHECK(settings_value("lock_sight = 2", "lock_sight", 0, 0, 2) == 2);
    CHECK(settings_value("v=2147483647", "v", 0, 0, INT_MAX) == INT_MAX);
    CHECK(settings_value("v=2147483648", "v", 7, 0, INT_MAX) == 7);
    CHECK(settings_value("visuals=nope\n", "visuals", 1, 0, 1) == 1);
    CHECK(settings_value("visuals=0\n", "visuals", 1, 0, 1) == 0);
    CHECK(settings_value("heat_haze=0\n", "visuals", 1, 0, 1) == 1);
    CHECK(settings_value("render_scale=3\n", "render_scale", 0, 0, 3) == 3);
    CHECK(settings_value("frame_rate=3\n", "frame_rate", 0, 0, 2) == 0);
    CHECK(settings_value("anti_aliasing=\n", "anti_aliasing", 1, 0, 1) == 1);
    printf("settings_value: %d/%d passed\n", checks-fails, checks);
    return fails ? 1 : 0;
}
