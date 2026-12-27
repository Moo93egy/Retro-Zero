#include "app_platform.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <algorithm>
#include <dirent.h>
#include <fcntl.h>
#include <linux/fb.h>
#include <string>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../Tv/picture.h"
#include "../Utils/home_path.h"

// Registers evdev descriptors as LVGL input devices.
void init_ui_input_devices(std::vector<int> &input_fds)
{
    for (int i = 0; i < 32; ++i) {
        char path[64];
        snprintf(path, sizeof(path), "/dev/input/event%d", i);
        int fd = open(path, O_RDONLY | O_NONBLOCK);
        if (fd >= 0) {
            input_fds.push_back(fd);
            fprintf(stderr, "cp0-retro input: opened %s\n", path);
        }
    }
}

namespace {

std::string g_battery_supply_dir;

std::string lower_copy(std::string value)
{
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return value;
}

bool read_first_line(const std::string &path, std::string &out)
{
    FILE *fp = fopen(path.c_str(), "r");
    if (!fp) return false;

    char line[64] {};
    const bool ok = fgets(line, sizeof(line), fp) != nullptr;
    fclose(fp);

    if (!ok) return false;

    out = line;
    while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) {
        out.pop_back();
    }

    return !out.empty();
}

bool ensure_battery_dir()
{
    if (!g_battery_supply_dir.empty()) {
        struct stat st {};
        if (stat(g_battery_supply_dir.c_str(), &st) == 0 && S_ISDIR(st.st_mode)) {
            return true;
        }
        g_battery_supply_dir.clear();
    }

    static const char *kKnown[] = {
        "/sys/class/power_supply/max170xx_battery",
        "/sys/class/power_supply/battery",
        "/sys/class/power_supply/BAT0",
        "/sys/class/power_supply/BAT1",
    };

    for (const char *dir : kKnown) {
        if (!dir || !dir[0]) continue;
        const std::string cap = std::string(dir) + "/capacity";
        struct stat st {};
        if (stat(cap.c_str(), &st) == 0 && S_ISREG(st.st_mode)) {
            g_battery_supply_dir = dir;
            return true;
        }
    }

    DIR *dp = opendir("/sys/class/power_supply");
    if (!dp) return false;

    struct dirent *entry = nullptr;
    while ((entry = readdir(dp)) != nullptr) {
        const char *name = entry->d_name;
        if (!name || name[0] == '.' || name[0] == '\0') continue;

        const std::string dir = std::string("/sys/class/power_supply/") + name;
        const std::string cap = dir + "/capacity";

        struct stat st {};
        if (stat(cap.c_str(), &st) == 0 && S_ISREG(st.st_mode)) {
            closedir(dp);
            g_battery_supply_dir = dir;
            return true;
        }
    }

    closedir(dp);
    return false;
}

// Shows the menu on the monitor too: whenever LVGL has drawn something, the finished screen is read back from the LCD.
struct LcdCopy {
    int fd = -1;
    const uint8_t *map = nullptr;
    size_t size = 0;
    fb_var_screeninfo var {};
    fb_fix_screeninfo fix {};

    void open_lcd(const char *path)
    {
        close_lcd();
        fd = open(path, O_RDONLY | O_CLOEXEC);
        if (fd < 0 || ioctl(fd, FBIOGET_VSCREENINFO, &var) < 0 || ioctl(fd, FBIOGET_FSCREENINFO, &fix) < 0 ||
            (var.bits_per_pixel != 16 && var.bits_per_pixel != 32)) {
            close_lcd();
            return;
        }
        size = static_cast<size_t>(fix.line_length) * (var.yoffset + var.yres);
        void *at = mmap(nullptr, size, PROT_READ, MAP_SHARED, fd, 0);
        if (at == MAP_FAILED) close_lcd();
        else map = static_cast<const uint8_t *>(at);
    }

    void close_lcd()
    {
        if (map) munmap(const_cast<uint8_t *>(map), size);
        if (fd >= 0) close(fd);
        map = nullptr;
        fd = -1;
    }
} g_lcd;

void copy_to_monitor(lv_event_t *)
{
    if (!g_lcd.map) return;
    tv::Source picture;
    picture.data = g_lcd.map + static_cast<size_t>(g_lcd.fix.line_length) * g_lcd.var.yoffset;
    picture.w = static_cast<int>(g_lcd.var.xres);
    picture.h = static_cast<int>(g_lcd.var.yres);
    picture.stride = g_lcd.fix.line_length;
    picture.pixels = g_lcd.var.bits_per_pixel == 32 ? tv::Pixels::Xrgb8888 : tv::Pixels::Rgb565;
    tv::offer(picture);
}

} // namespace

// Creates the LVGL framebuffer display backend.
lv_display_t *init_ui_display()
{
    const std::string path = lcd_device();
    const char *device = path.c_str();

    lv_display_t *disp = lv_linux_fbdev_create();
    if (!disp) {
        fprintf(stderr, "cp0-retro: lv_linux_fbdev_create failed\n");
        return nullptr;
    }

    lv_linux_fbdev_set_file(disp, device);
    fprintf(stderr, "cp0-retro: framebuffer %s\n", device);
    g_lcd.open_lcd(device);
    lv_display_add_event_cb(disp, copy_to_monitor, LV_EVENT_RENDER_READY, nullptr);
    return disp;
}


// Reads battery state from sysfs for the launcher status bar.
bool read_ui_power_status(UiPowerStatus &status)
{
    status = {};

    if (!ensure_battery_dir()) {
        return false;
    }

    std::string cap_text;
    if (read_first_line(g_battery_supply_dir + "/capacity", cap_text)) {
        status.percentage = std::atoi(cap_text.c_str());
        if (status.percentage < 0) status.percentage = 0;
        if (status.percentage > 100) status.percentage = 100;
        status.available = true;
    }

    std::string state;
    if (read_first_line(g_battery_supply_dir + "/status", state)) {
        const std::string lower = lower_copy(state);
        status.charging = lower.find("charging") != std::string::npos;
    }

    return status.available;
}
