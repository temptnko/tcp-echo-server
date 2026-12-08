#include "include/net.h"
#include "include/options.h"
#include <getopt.h>
#include <stdio.h>

void printUse(void) {
  fprintf(stdout, "Usage ./server [flags]\n"
                  "This program can be freely run without any flags.\n"
                  "Flags:\n"
                  "  -h, --help                     Prints this text\n"
                  "  -p <port>, --port <port>       Used to select specific "
                  "port where to bind socket.\n"
                  "  -v, --verbose                 When used tcp server "
                  "reports each device conected\n");
}

static struct option longOptions[] = {{"help", no_argument, 0, 'h'},
                                      {"verbose", no_argument, 0, 'v'},
                                      {"port", required_argument, 0, 'p'},
                                      {0, 0, 0, 0}};

int main(int argc, char *argv[]) {
  int optionVal;
  options_t options = {0};

  while ((optionVal = getopt_long(argc, argv, "hvp:", longOptions, NULL)) !=
         -1) {
    switch (optionVal) {
    case 'h':
      printUse();
      return 0;
    case 'v':
      options.verbose = 1;
      break;
    case 'p':
      options.portOption = 1;
      options.port = optarg;
      if (options.port == NULL) {
        fprintf(stderr, "specify port to which socket will be binded to\n");
        return 1;
      }
      break;
    default:
      break;
    }
  }
  if (service(&options) != 0)
    return 1;

  return 0;
}
