# MINI YAML

**MINI YAML** is a tiny, zero-dependency YAML parser written in C. It is designed for embedded systems, small utilities, and projects where pulling a full YAML library is undesirable.

> ⚠️ This is a **minimal parser**, not a full YAML 1.2 implementation.

---

## Features

* Zero external dependencies
* Single-header library (`mini_yaml.h`)
* Simple key-value access using dot notation
* Small footprint, suitable for embedded and low-level projects
* Easy integration (just include the header)

---

## Supported YAML Syntax

MINI YAML supports a **restricted subset** of YAML:

* Nested mappings using indentation
* Scalar string values
* Dot-notation access (`server.host`)

### Example Supported YAML

```yaml
server:
  host: localhost
  port: 8080
```

---

## Not Supported

* Sequences / arrays (`- item`)
* Multiline strings
* Anchors & aliases
* Type inference (everything is treated as a string)
* Advanced YAML features (tags, complex keys, etc.)

---

## Installation

Just add the header file to your project:

```bash
cp mini_yaml.h /your/include/path
```

Then include it in your source:

```c
#include "mini_yaml.h"
```

---

## Example Usage

```c
#include "mini_yaml.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    yaml_doc_t doc;

    if (yaml_parse_file("test.yaml", &doc) == 0)
        return -1;

    printf("doc count: %d\n", doc.count);

    /* server.host */
    const yaml_entry_t *host = yaml_get(&doc, "server.host");

    if (host)
        printf("server.host = %s\n", host->value);

    return 0;
}
```

---

## API Overview

### `int yaml_parse_file(const char *path, yaml_doc_t *doc);`

Parses a YAML file and populates a `yaml_doc_t` structure.

* Returns non-zero on success
* Returns `0` on failure

---

### `const yaml_entry_t *yaml_get(const yaml_doc_t *doc, const char *key);`

Retrieves a value using dot-notation.

Example:

```c
yaml_get(&doc, "server.host");
```

Returns `NULL` if the key is not found.

---

## Memory Management

* The parser allocates memory internally
* Make sure to call the appropriate cleanup function (if provided) or free resources according to the implementation

> Refer to `mini_yaml.h` for exact ownership semantics.

---

## Use Cases

* Embedded systems
* Configuration files for small tools
* Boot-time or early-init configuration parsing
* Projects where libc + header-only libraries are preferred

---

## License

MIT License (or specify your license here)

---

## Disclaimer

This project intentionally prioritizes **simplicity and size** over YAML compliance. If you need full YAML support, consider libraries like `libyaml` or `yaml-cpp`.
