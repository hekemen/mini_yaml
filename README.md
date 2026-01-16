## MINI YAML - ZERO DEPENCECY YAML PARSER FOR C
 Just add mini_yaml.h in your include directory.
 example usage;

 ```
#include "mini_yaml.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    yaml_doc_t doc;

    if (yaml_parse_file("test.yaml", &doc) == 0)
        return -1
       
    printf("doc count: %d", doc.count);

    /* server.host */
    const yaml_entry_t *host = yaml_get(&doc, "server.host");

    printf("server.host=%s", host->value);
}
```