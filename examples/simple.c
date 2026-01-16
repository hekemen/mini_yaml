#include "mini_yaml.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    yaml_doc_t doc;

    if (yaml_parse_file("./test.yaml", &doc) == 0) {
        printf("file open error\n");
        return -1;
    }
       
    printf("doc count: %d\n", doc.count);

    /* server.host */
    const yaml_entry_t *host = yaml_get(&doc, "server.host");

    if (host == NULL)
        return -1;

    printf("server.host=%s\n", host->value);

    return 0;
}