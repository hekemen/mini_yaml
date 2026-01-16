#ifndef MINI_YAML_H
#define MINI_YAML_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define YAML_MAX_DEPTH 8
#define YAML_MAX_KEY   64
#define YAML_MAX_VAL   128

typedef enum {
    YAML_STRING,
    YAML_INT,
    YAML_BOOL
} yaml_type_t;

typedef struct {
    char key[YAML_MAX_KEY];
    char value[YAML_MAX_VAL];
    yaml_type_t type;
    int depth;
} yaml_entry_t;

typedef struct {
    yaml_entry_t entries[128];
    int count;
} yaml_doc_t;

/* trim helpers */
static inline char *yaml_ltrim(char *s) {
    while (isspace(*s)) s++;
    return s;
}

static inline void yaml_rtrim(char *s) {
    char *e = s + strlen(s) - 1;
    while (e >= s && isspace(*e)) *e-- = 0;
}

/* parse scalar type */
static inline yaml_type_t yaml_detect_type(const char *v) {
    if (!strcmp(v, "true") || !strcmp(v, "false"))
        return YAML_BOOL;
    for (const char *p = v; *p; p++)
        if (!isdigit(*p) && *p != '-')
            return YAML_STRING;
    return YAML_INT;
}

/* main parse function */
static inline int yaml_parse_file(const char *path, yaml_doc_t *doc) {
    FILE *f = fopen(path, "r");
    if (!f) return -1;

    char line[256];
    doc->count = 0;

    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#' || line[0] == '\n')
            continue;

        int indent = 0;
        while (line[indent] == ' ') indent++;

        char *p = yaml_ltrim(line);
        yaml_rtrim(p);

        char *colon = strchr(p, ':');
        if (!colon) continue;

        *colon = 0;
        char *key = p;
        char *val = yaml_ltrim(colon + 1);

        yaml_entry_t *e = &doc->entries[doc->count++];
        strncpy(e->key, key, YAML_MAX_KEY - 1);
        strncpy(e->value, val, YAML_MAX_VAL - 1);
        e->depth = indent / 2;
        e->type = yaml_detect_type(val);
    }

    fclose(f);
    return 0;
}

static inline int 
yaml_split_path(const char *path, char parts[][YAML_MAX_KEY]) {
    int count = 0;
    const char *p = path;
    const char *start = p;

    while (1) {
        if (*p == '.' || *p == '\0') {
            int len = p - start;
            if (len <= 0 || len >= YAML_MAX_KEY)
                return -1;

            strncpy(parts[count], start, len);
            parts[count][len] = 0;
            count++;

            if (*p == '\0')
                break;

            start = p + 1;
        }
        p++;
    }
    return count;
}

static inline const yaml_entry_t *
yaml_get(const yaml_doc_t *doc, const char *path) {
    char parts[YAML_MAX_DEPTH][YAML_MAX_KEY];
    int levels = yaml_split_path(path, parts);
    if (levels <= 0)
        return NULL;

    int parent_index = -1;
    int parent_depth = -1;

    for (int level = 0; level < levels; level++) {
        int found = 0;

        for (int i = parent_index + 1; i < doc->count; i++) {
            const yaml_entry_t *e = &doc->entries[i];

            /* once we exit parent scope, stop */
            if (parent_index >= 0 && e->depth <= parent_depth)
                break;

            if (e->depth == level &&
                strcmp(e->key, parts[level]) == 0) {
                parent_index = i;
                parent_depth = e->depth;
                found = 1;
                break;
            }
        }

        if (!found)
            return NULL;
    }

    return &doc->entries[parent_index];
}


#endif /* MINI_YAML_H */
