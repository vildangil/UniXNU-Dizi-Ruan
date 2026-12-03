// SPDX-License-Identifier: BSD-2-Clause-Patent
/* Stand-ins for the parts of the ruan port that dizi does not build (scripts/build-boot-progress-ruan.py): its RAM root and the
 * Bluetooth and video stages, which need sources fetched outside git (.cache/QcaBluetooth, .cache/QcomIris). Functions report
 * "not available"; GPU, display, touch, buttons, battery, backlight, CPU frequency, Wi-Fi host and audio are the real ruan code. */
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* RAM root (ruan only): dizi's Data volume comes from dizi-data-volume.patch. */
void ram_data_describe(char *text, size_t size) { if (text && size) text[0] = 0; }

/* NativeRamBlock (Data seed) weak-imports this to hand the loader's packed seed pages back to the VM; dizi's XNU has no
 * such hook, and the static kernel link needs a definition. false = keep the boot memory (ruan's RamBlockNoStore.c). */
bool ml_static_mfree_prepare(uintptr_t address, size_t size) { (void)address; (void)size; return false; }

/* Bluetooth (RuanBluetooth.cpp + QcaBluetooth) and video (RuanVideo.cpp + QcomIris) are not built on dizi yet: their stages
 * report "not built" and do nothing. */
void ruan_bt_init(void) {}
void ruan_bt_start(void) {}
const char *ruan_bt_status_str(void) { return "not built on dizi"; }
unsigned ruan_bt_log(unsigned i, char *out, unsigned len) { (void)i; if (out && len) out[0] = 0; return 0; }
void ruan_video_init(void) {}
void ruan_video_start(void) {}
const char *ruan_video_status_str(void) { return "not built on dizi"; }
unsigned ruan_video_log(unsigned i, char *out, unsigned len) { (void)i; if (out && len) out[0] = 0; return 0; }

/* The ath11k Wi-Fi module (RuanWifi.cpp, RUAN_WIFI_MODULE=1 on ruan) is not built yet: its status words read 0. */
volatile int32_t native_wlan_stats[16];
char native_wlan_bss[224];
char *native_wlan_lines;
volatile uint32_t native_wlan_lines_n;
