#include "mini_yaml.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASSERT(cond, msg)                         \
    do {                                          \
        if (!(cond)) {                            \
            fprintf(stderr, "FAIL: %s\n", msg);   \
            return 1;                             \
        }                                         \
    } while (0)

int main(void) {
    yaml_doc_t doc;

    /* parse file */
    ASSERT(yaml_parse_file("test.yaml", &doc) == 0,
           "yaml_parse_file failed");

    ASSERT(doc.count == 4, "unexpected number of entries");

    /* server.host */
    const yaml_entry_t *host = yaml_get(&doc, "server.host");
    ASSERT(host != NULL, "missing server.host");
    ASSERT(strcmp(host->value, "localhost") == 0,
           "server.host value mismatch");
    ASSERT(host->type == YAML_STRING,
           "server.host type mismatch");

    /* server.port */
    const yaml_entry_t *port = yaml_get(&doc, "server.port");
    ASSERT(port != NULL, "missing server.port");
    ASSERT(atoi(port->value) == 8080,
           "server.port value mismatch");
    ASSERT(port->type == YAML_INT,
           "server.port type mismatch");

    /* debug */
    const yaml_entry_t *debug = yaml_get(&doc, "debug");
    ASSERT(debug != NULL, "missing debug");
    ASSERT(strcmp(debug->value, "true") == 0,
           "debug value mismatch");
    ASSERT(debug->type == YAML_BOOL,
           "debug type mismatch");

    printf("OK: all tests passed\n");
    return 0;
}
