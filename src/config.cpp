//
// Created by awalol on 2026/5/4.
//

#include "config.h"

#include <cmath>
#include <cstddef>
#include <cstring>

#include "utils.h"
#include "status_gpio.h"
#include "state_override.h"
#include "hardware/flash.h"
#include "flash_safe.h"
#include "flash_layout.h"
#include "display_table.h"
#include "pico/btstack_flash_bank.h"
#include "hardware/sync.h"
#include "pico/cyw43_arch.h"

constexpr uint32_t CONFIG_MAGIC = 0x66ccff00;
constexpr uint16_t CONFIG_VERSION = 1;
static Config config{};
bool is_dse = false;

// 编译期保护
// 判断Config结构体是否能放进flash 256bytes
static_assert(sizeof(Config) <= FLASH_PAGE_SIZE);
// 配置区起始地址必须按 flash sector 对齐。
static_assert(CONFIG_FLASH_OFFSET % FLASH_SECTOR_SIZE == 0);

uint32_t calc_config_crc(const Config &con) {
    return crc32(reinterpret_cast<const uint8_t *>(&con.body), sizeof(Config_body));
}

// The start of saved state in flash, as an address, for tools/check_flash_reserved.py
// (flash_layout.h). Nothing reads it: CMakeLists.txt keeps it in the image.
extern "C" __attribute__((used)) const uint32_t ds5_reserved_flash_start = XIP_BASE + RESERVED_FLASH_OFFSET;

const Config *flash_config() {
    return reinterpret_cast<const Config *>(XIP_BASE + CONFIG_FLASH_OFFSET);
}

// Every field of `c` in range, as load reads a page: an out-of-range value
// (0xFF from erased flash or a shorter body from older firmware) takes its
// default.
static void config_normalise(Config &c) {
    // valid config and set default value
    // error: LOGGED-OK — printf; a blank or old sector gets defaults; RAM then differs from flash, which the app shows as unsaved settings (identity [19] bit0)
    if (c.magic != CONFIG_MAGIC) {
        c.magic = CONFIG_MAGIC;
        printf("[Config] Config Magic Header is invalid\n");
    }
    if (c.version != CONFIG_VERSION) {
        c.version = CONFIG_VERSION;
        printf("[Config] Config Version is invalid\n");
    }
    if (c.size != sizeof(Config_body)) {
        c.size = sizeof(Config_body);
        printf("[Config] Config Body size is invalid\n");
    }
    auto body = &c.body;
    if (std::isnan(body->haptics_gain) || body->haptics_gain < 1.0f || body->haptics_gain > 6.0f) {
        body->haptics_gain = 1.0f;
        printf("[Config] Haptics Gain value is invalid\n");
    }
    if (std::isnan(body->haptics_gain_right) || body->haptics_gain_right < 1.0f || body->haptics_gain_right > 6.0f) {
        body->haptics_gain_right = body->haptics_gain;
    }
    if (std::isnan(body->speaker_volume) || body->speaker_volume < -100 || body->speaker_volume > 12) {
        body->speaker_volume = 0;  // OLED Edition: 0 dB default (unity); -100 would be silent
        printf("[Config] Speaker Volume is invalid, defaulting to 0 dB\n");
    }
    if (body->inactive_time < 5 || body->inactive_time > 60) {
        body->inactive_time = 30;
        printf("[Config] Inactive time is invalid\n");
    }
    if (body->disable_inactive_disconnect > 1) {
        body->disable_inactive_disconnect = 0;
        printf("[Config] disable_auto_disconnect is invalid\n");
    }
    if (body->disable_pico_led > 1) {
        body->disable_pico_led = 0;
        printf("[Config] disable_pico_led is invalid\n");
    }
    if (body->polling_rate_mode > 3) {  // 3 = 1000 Hz (protocol 1.22)
        // Fresh / erased config: 500 Hz (upstream 501d435). A saved rate is
        // valid and never reaches this line, so nobody's choice changes.
        body->polling_rate_mode = 1;
        printf("[Config] polling_rate_mode is invalid\n");
    }
    if (body->audio_buffer_length < 16 || body->audio_buffer_length > kAudioBufferMax) {
        body->audio_buffer_length = 64;
        printf("[Config] haptics_buffer_length is invalid\n");
    } else if (body->audio_buffer_length < kAudioBufferMin) {
        // Upstream #252: below 28 the speaker garbles; keep the user's low
        // latency as close as works instead of jumping back to 64.
        body->audio_buffer_length = kAudioBufferMin;
    }
    if (body->controller_mode > 2) {
        body->controller_mode = 2;
        printf("[Config] controller_mode is invalid\n");
    }
    if (body->current_slot >= 4) {
        body->current_slot = 0;
        printf("[Config] current_slot is invalid\n");
    }
    if (body->auto_haptics_enable > 3) {
        body->auto_haptics_enable = 0; // Off: only vibrate when the game sends haptics
        printf("[Config] auto_haptics_enable invalid, defaulting to 0 (Off)\n");
    }
    if (body->auto_haptics_gain > 200) {
        body->auto_haptics_gain = 100;
        printf("[Config] auto_haptics_gain invalid, defaulting to 100\n");
    }
    if (body->auto_haptics_lowpass > 3) {
        body->auto_haptics_lowpass = 1; // 160 Hz
        printf("[Config] auto_haptics_lowpass invalid, defaulting to 1 (160 Hz)\n");
    }
    if (body->lightbar_mode > 8) { // 0..7 OLED modes + 8 = HOST passthrough (default)
        body->lightbar_mode = 8;
        printf("[Config] lightbar_mode invalid, defaulting to 8 (HOST passthrough)\n");
    }
    // lb_fav_{r,g,b} need no validation — any 0..255 is a legal color, and an
    // erased flash sector (0xFF) yields 4 white favorites, a usable default.
    if (body->screen_dim_timeout > 250) { // 0xFF erased / out of range → default
        body->screen_dim_timeout = 2;     // mirrors the original 2-min dim tier
        printf("[Config] screen_dim_timeout invalid, defaulting to 2 min\n");
    }
    if (body->screen_off_timeout > 250) {
        body->screen_off_timeout = 15;    // mirrors the original 15-min off tier
        printf("[Config] screen_off_timeout invalid, defaulting to 15 min\n");
    }
    if (body->bt_mic_enable > 1) {        // 0xFF erased / upgrade → default ON
        body->bt_mic_enable = 1;
        printf("[Config] bt_mic_enable invalid, defaulting to 1 (on)\n");
    }
    if (body->screen_brightness > 3) {    // kBrightLevels has 4 entries (0..3)
        body->screen_brightness = 0;      // full brightness
        printf("[Config] screen_brightness invalid, defaulting to 0 (full)\n");
    }
    if (body->controller_wakes_display > 1) { // 0xFF erased / upgrade → default ON
        body->controller_wakes_display = 1;
        printf("[Config] controller_wakes_display invalid, defaulting to 1 (on)\n");
    }
    if (body->narrator_voice < 1 || body->narrator_voice > 7) body->narrator_voice = 0xFF; // off
    // Protocol 1.13. 0xFF (erased flash, a body from older firmware) is out of
    // range for each, so they start at their defaults.
    if (body->trigger_reduce > 10) body->trigger_reduce = 0;   // the game's own strength
    if (body->speaker_gain > 7) body->speaker_gain = 0;         // the game's own
    if (body->lock_volume > 1) body->lock_volume = 0;
    if (body->mic_select > 2) body->mic_select = 0;             // auto
    if (body->speaker_select > 3) body->speaker_select = 0;     // auto
    if (!status_gpio_pin_valid(body->status_gpio_pin)) body->status_gpio_pin = kStatusGpioOff;
    if (body->status_gpio_mode > 1) body->status_gpio_mode = 0;
    if (body->mic_level > kMicLevelMax) body->mic_level = 0;    // protocol 1.16: follow the PC
    if (body->mic_echo_cancel > 1) body->mic_echo_cancel = 1;   // protocol 1.17: on
    if (body->packet_mode > 1) body->packet_mode = 0;           // protocol 1.22: the packed 0x39
    if (body->disconnect_on_dock > 1) body->disconnect_on_dock = 0;  // protocol 1.22: off
    if (body->keys_mouse > 1) body->keys_mouse = 0;             // protocol 1.24: off
    if (body->oled_rotate > 1) body->oled_rotate = 0;           // protocol 1.25: as mounted
    if (c.power_flags & ~POWER_FLAGS_MASK) c.power_flags = POWER_FLAGS_DEFAULT; // 0xFF erased / older firmware
    c.display_id = display::resolve(c.display_id);  // 0xFF from firmware before 1.21: the Pico-OLED-1.3
    if (body->config_version != CONFIG_VERSION) {
        body->config_version = CONFIG_VERSION;
        printf("[Config] Warning: Config may breaking change\n");
    }
}

void config_valid() { config_normalise(config); }

// True when the settings in RAM differ from the ones saved in flash (or
// nothing valid is saved yet). Core 0 only, like every flash write, so the
// XIP read never races a write.
bool config_unsaved() {
    const Config *saved = flash_config();
    // error: NOT-WORTH — nothing; reads which copy to start from (no valid save yet = the RAM copy), not a failure
    // display_id as it resolves: a page from older firmware (0xFF) isn't an unsaved change.
    return saved->magic != CONFIG_MAGIC || memcmp(&saved->body, &config.body, sizeof(Config_body)) != 0 ||
           saved->power_flags != config.power_flags || display::resolve(saved->display_id) != config.display_id;
}

// A saved page is intact when its magic is ours and its CRC matches the body
// its writer saved: `size` bytes (a body saved by older firmware is shorter,
// its CRC covers only its own length, and the flash after it reads 0xFF).
static bool config_page_intact(const Config *page) {
    // error: NOT-WORTH — nothing; reads which copy to start from (blank or another firmware's sector), not a failure
    if (page->magic != CONFIG_MAGIC) return false;
    // error: LOGGED-OK — the caller prints it and loads defaults (shown as unsaved settings in the app); a size past the page can't be ours
    if (page->size == 0 || page->size > FLASH_PAGE_SIZE - offsetof(Config, body)) return false;
    // error: LOGGED-OK — the caller prints a CRC mismatch and loads defaults (shown as unsaved settings in the app)
    return page->crc32 == crc32(reinterpret_cast<const uint8_t *>(page) + offsetof(Config, body), page->size);
}

// The sector config used before 31055a1 (the last one). On the Pico W that is
// inside BTstack's link-key bank (the last two sectors there), so it's never
// ours to erase; on the Pico 2 W the bank sits below it.
static constexpr bool kLegacyOutsideBank =
    LEGACY_CONFIG_FLASH_OFFSET >= PICO_FLASH_BANK_STORAGE_OFFSET + PICO_FLASH_BANK_TOTAL_SIZE ||
    LEGACY_CONFIG_FLASH_OFFSET + FLASH_SECTOR_SIZE <= PICO_FLASH_BANK_STORAGE_OFFSET;

static const Config *legacy_config() {
    return reinterpret_cast<const Config *>(XIP_BASE + LEGACY_CONFIG_FLASH_OFFSET);
}

// Erase the legacy copy once the new sector holds a verified one, so a later
// bad new copy (power lost during a save) can't bring the old settings back.
static void invalidate_legacy_config() {
    // error: NOT-WORTH — nothing; on the Pico W the legacy sector is BTstack's, never erased (compile-time)
    if (!kLegacyOutsideBank) return;
    alignas(4) uint8_t blank[FLASH_PAGE_SIZE];
    memset(blank, 0xff, sizeof(blank));
    // error: LOGGED-OK — printf; the legacy copy stays intact and the next boot erases it again (the new copy is the one loaded either way)
    if (!flash_sector_write(LEGACY_CONFIG_FLASH_OFFSET, blank)) printf("[Config] Legacy sector erase skipped\n");
}

// A body shorter than ours, saved by older firmware: the bytes after its
// `size` aren't body. Protocol 1.14 firmware with the 49-byte body
// (0.9.5-dev.9) kept power_flags right there, which newer firmware read as
// mic_level (and lost the PC sleep options); before 1.14 that byte was 0xFF.
// So that byte is the power flags, and the body after `size` reads as erased
// flash (each newer field at its default).
static void take_short_body(Config &dst, const Config *page) {
    // error: NOT-WORTH — not a failure: a full-length body has nothing to fill in
    if (dst.size >= sizeof(Config_body)) return;
    const auto *saved_body = reinterpret_cast<const uint8_t *>(page) + offsetof(Config, body);
    dst.power_flags = saved_body[dst.size];
    // The display choice follows the power flags (0xFF on every page saved
    // before 1.21, which takes the default).
    dst.display_id = saved_body[dst.size + 1];
    memset(reinterpret_cast<uint8_t *>(&dst.body) + dst.size, 0xFF, sizeof(Config_body) - dst.size);
}

static void config_take_short_body(const Config *page) { take_short_body(config, page); }

// The saved settings as config_load() reads them, for a save that changes one
// field only (narrator, power flags, display): an intact page, its shorter
// body from older firmware read as take_short_body() does and normalised as
// config_valid() does; else (nothing
// valid saved, or a page failing its CRC) the RAM copy. Copying any page with
// our magic took an older page's power flags as mic_level and re-blessed a
// page that failed its CRC (review fw-usb-bt N4).
static Config saved_page_or_ram() {
    const Config *saved = flash_config();
    // error: NOT-WORTH — nothing; reads which copy to start from (no valid save yet = the RAM copy), not a failure
    if (!config_page_intact(saved)) return config;
    Config page = *saved;
    take_short_body(page, saved);
    // Each field as load reads it: a short body's 0xFF fields at their
    // defaults, so the saved copy then matches RAM (config_unsaved).
    config_normalise(page);
    return page;
}

void config_load() {
    // error: LOGGED-OK — checked below: a bad copy prints and loads defaults (or migrates), shown as unsaved settings in the app
    const bool intact = config_page_intact(flash_config());
    memcpy(&config, flash_config(), sizeof(Config));
    // error: NOT-WORTH — nothing; a bad or erased legacy copy is simply not migrated (the usual case)
    const bool legacy_intact = config_page_intact(legacy_config());

    if (!intact) {
        // error: LOGGED-OK — printf; a torn or corrupt save loads defaults (below), shown as unsaved settings in the app
        if (config.magic == CONFIG_MAGIC) printf("[Config] Saved config fails its CRC\n");
        // First boot after the sector move: carry saved settings over from the
        // old last-sector location if they're intact (magic + CRC). The legacy
        // copy is erased only after the new one is written and verified, so a
        // power loss at any point leaves one intact copy: an interrupted save
        // migrates again on the next boot.
        // error: LOGGED-OK — printf on migration; a bad legacy copy is ignored (defaults, shown as unsaved settings)
        if (legacy_intact) {
            printf("[Config] Migrating config from the legacy sector\n");
            memcpy(&config, legacy_config(), sizeof(Config));
            config_take_short_body(legacy_config());
            config_valid();
            // error: LOGGED-OK — printf; boot-time init save of the migrated settings: the RAM copy works now and the next boot retries the migration
            if (config_save()) invalidate_legacy_config();
            return;
        }
        // Blank, another firmware's or a corrupt sector: every setting at its
        // default (as erased flash), not whatever in-range bytes it holds.
        memset(&config.body, 0xFF, sizeof(config.body));
        config.power_flags = 0xFF;
        config.display_id = 0xFF;
    } else {
        config_take_short_body(flash_config());
        // A migration that lost power after the new copy was saved: finish it.
        if (legacy_intact) invalidate_legacy_config();
    }

    config_valid();
}

// Reset RAM-resident config body to firmware defaults (the display choice
// stays: it says what hardware is fitted, not a preference). Caller must
// config_save() to persist. Filling with 0xFF mirrors the byte pattern
// of a freshly-erased flash sector, so every field fails validity and
// gets re-initialized to its documented default by config_valid().
void config_default() {
    memset(&config.body, 0xFF, sizeof(config.body));
    config.power_flags = 0xFF;
    config_valid();
}

void config_default_keep_slot(uint8_t slot) {
    config_default();
    config.body.current_slot = slot;
    config_valid();  // an out-of-range slot reads as 0, as on load
}

static bool write_config(Config &con) {
    con.crc32 = calc_config_crc(con);
    alignas(4) uint8_t page[FLASH_PAGE_SIZE];
    memset(page, 0xff, sizeof(page));
    memcpy(page, &con, sizeof(Config));

    // error: SHOWN — passed up; the callers report it (0xF1 CMD_RESULT_FAILED to the app, the OLED's "Save FAIL")
    if (!flash_sector_write(CONFIG_FLASH_OFFSET, page)) {
        printf("[Flash] core1 lockout timed out, write skipped\n");
        // error: SHOWN — passed up; the callers report it (0xF1 CMD_RESULT_FAILED to the app, the OLED's "Save FAIL")
        return false;
    }

    Config verify{};
    memcpy(&verify, flash_config(), sizeof(verify));
    const auto verify_crc32 = calc_config_crc(verify);
    // error: SHOWN — passed up; the callers report it (0xF1 CMD_RESULT_FAILED to the app, the OLED's "Save FAIL")
    if (verify_crc32 == con.crc32) {
        printf("[Config] Config write flash verify success\n");
        return true;
    }
    printf("[Config] Config write flash verify failed\n");
    // error: SHOWN — passed up; the callers report it (0xF1 CMD_RESULT_FAILED to the app, the OLED's "Save FAIL")
    return false;
}

// error: SHOWN — passed up; the callers report it (0xF1 CMD_RESULT_FAILED to the app, the OLED's "Save FAIL")
bool config_save() { return write_config(config); }

bool config_save_narrator(uint8_t value) {
    config.body.narrator_voice = value;
    config_valid();
    // Flash's copy with only this byte changed; nothing valid saved yet = RAM.
    Config page = saved_page_or_ram();
    page.magic = CONFIG_MAGIC;
    page.version = CONFIG_VERSION;
    page.size = sizeof(Config_body);  // an older, shorter body grows here
    page.body.narrator_voice = config.body.narrator_voice;
    if (page.power_flags & ~POWER_FLAGS_MASK) page.power_flags = POWER_FLAGS_DEFAULT;
    // error: SHOWN — passed up; the callers report it (0xF1 CMD_RESULT_FAILED to the app, the OLED's "Save FAIL")
    return write_config(page);
}

bool config_save_current_slot(uint8_t slot) {
    config.body.current_slot = slot;
    config_valid();
    // Flash's copy with only this byte changed; nothing valid saved yet = RAM.
    Config page = saved_page_or_ram();
    page.magic = CONFIG_MAGIC;
    page.version = CONFIG_VERSION;
    page.size = sizeof(Config_body);
    page.body.current_slot = config.body.current_slot;
    if (page.power_flags & ~POWER_FLAGS_MASK) page.power_flags = POWER_FLAGS_DEFAULT;
    // error: SHOWN — passed up; the callers report it (0xF1 CMD_RESULT_FAILED to the app, the OLED's "Save FAIL")
    return write_config(page);
}

uint8_t config_power_flags() { return config.power_flags; }

void config_set_power_flags(uint8_t flags) {
    config.power_flags = flags;
    config_valid();
}

bool config_save_power_flags(uint8_t flags) {
    // error: SHOWN — CMD_RESULT_FAILED in 0xF1 (0x17 also checks the bits first and answers INVALID)
    if (flags & ~POWER_FLAGS_MASK) return false;
    config.power_flags = flags;
    // Flash's copy with only these bits changed; nothing valid saved yet = RAM.
    Config page = saved_page_or_ram();
    page.magic = CONFIG_MAGIC;
    page.version = CONFIG_VERSION;
    page.size = sizeof(Config_body);
    page.power_flags = flags;
    // error: SHOWN — passed up; the callers report it (0xF1 CMD_RESULT_FAILED to the app, the OLED's "Save FAIL")
    return write_config(page);
}

uint8_t config_display_id() { return config.display_id; }

bool config_save_display_id(uint8_t id) {
    // error: SHOWN — CMD_RESULT_FAILED in 0xF1 (0x1B also checks the id first and answers INVALID)
    if (!display::is_supported(id)) return false;
    config.display_id = id;
    // Flash's copy with only this byte changed; nothing valid saved yet = RAM.
    Config page = saved_page_or_ram();
    page.magic = CONFIG_MAGIC;
    page.version = CONFIG_VERSION;
    page.size = sizeof(Config_body);
    if (page.power_flags & ~POWER_FLAGS_MASK) page.power_flags = POWER_FLAGS_DEFAULT;
    page.display_id = id;
    // error: SHOWN — passed up; the callers report it (0xF1 CMD_RESULT_FAILED to the app, the OLED's "Save FAIL")
    return write_config(page);
}

bool config_saved_keys_mouse() {
    const Config *saved = flash_config();
    // error: NOT-WORTH — nothing valid saved yet reads as off (the default), not a failure
    if (!config_page_intact(saved)) return false;
    Config page = *saved;
    take_short_body(page, saved);  // a body from older firmware: keys_mouse reads 0xFF, off
    config_normalise(page);
    return page.body.keys_mouse == 1;
}

const Config_body& get_config() {
    return config.body;
}

void set_config(const uint8_t *new_config, const uint16_t len) {
    const auto copy_len = len < sizeof(Config_body) ? len : sizeof(Config_body);
    // The narrator has its own command (0x0B): a settings write never changes
    // it, so a body long enough to reach the fields after it is safe to send.
    const uint8_t narrator = config.body.narrator_voice;
    memcpy(&config.body, new_config, copy_len);
    config.body.narrator_voice = narrator;
    config_valid();
    if (config.body.disable_pico_led) {
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, false);
    }else {
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, true);
    }
}

void set_config(const Config_body &new_config) {
    config.body = new_config;
    config_valid();
}
