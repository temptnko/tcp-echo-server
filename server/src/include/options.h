#ifndef OPTIONS_H
#define OPTIONS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  uint8_t portOption;
  char *port;
  uint8_t verbose;
} options_t;

#ifdef __cplusplus
}
#endif

#endif
