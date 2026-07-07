// SPDX-License-Identifier: MIT

#include <errno.h>
#include <string.h>
#include <unistd.h>

#include "audio.h"
#include "config.h"
#include "logger.h"
#include "openqti.h"

void logger(uint8_t level, char *format, ...) {}

uint8_t adb_state(void) {
  if (is_persistent_adb_enabled()) {
    fprintf(stdout, "Persistent ADB is enabled\n");
    return 1;
  }
  
  fprintf(stdout, "Persistent ADB is disabled\n");
  return 0;
}

uint8_t usb_audio_state(void) {
  if (get_configured_audio_output_mode() == AUDIO_MODE_USB) {
    fprintf(stdout, "USB Audio is enabled\n");
    return 1;
  }
  
  fprintf(stdout, "USB Audio is disabled\n");
  return 0;
}


int main(int argc, char **argv) {
  int ret;
  /* Set initial settings before moving to actual initialization */
  set_initial_config();

  /* Try to read the config file on top of the defaults */
  read_settings_from_file();

  while ((ret = getopt(argc, argv, "aun?")) != -1)
    switch (ret) {
    case 'a':
      return adb_state();

    case 'u':
      return usb_audio_state();

    case 'n':
      ret = is_internal_connect_enabled();
      if (ret) {
        fprintf(stdout, "Internal modem connectivity is enabled\n");
      } else {
        fprintf(stdout, "Internal modem connectivity is disabled\n");
      }
      return ret;

    default:
    case '?':
      fprintf(stdout, "openQTI config reader version %s \n", RELEASE_VER);
      fprintf(stdout, "Options:\n");
      fprintf(stdout, " -a: Is ADB enabled?\n");
      fprintf(stdout, " -u: Is USB audio enabled?\n");
      fprintf(stdout, " -n: Is internal networking enabled?\n");
      fprintf(stdout, " -v: Show build version\n");
      fprintf(stdout, " -?: Show this list\n");
      return 0;
    }



  return 0;
}