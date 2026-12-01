#ifndef CONFIG_H_INCLUDED
#define CONFIG_H_INCLUDED

typedef struct ConfigKVPair {
    char *key;
    char *val;
} ConfigKVPair;

typedef struct ConfigHeader {
    char *header_name;
    ConfigKVPair kv_pairs[64];
} ConfigHeader;

#endif
