#ifndef BATTLENETTER_CONFIG_H
#define BATTLENETTER_CONFIG_H

#include <stddef.h>

typedef enum
{
    CONFIG_OK,
    CONFIG_ERR_PATH,
    CONFIG_ERR_OPEN,
    CONFIG_ERR_SIZE,
    CONFIG_ERR_MEMORY,
    CONFIG_ERR_READ,
    CONFIG_ERR_PARSE,
    CONFIG_ERR_FORMAT,
} config_result;

/* Owned by the caller; release with config_accounts_free. */
typedef struct
{
    char *buffer;
    char **names;
    size_t count;
} config_accounts;

/*
 * Loads the saved Battle.net accounts (email addresses) from the config.
 *
 * Returns CONFIG_OK on success; the caller must release *out_accounts with
 * config_accounts_free(). An empty SavedAccountNames is a success with
 * count 0; a missing SavedAccountNames key is CONFIG_ERR_FORMAT. On failure,
 * returns an error code and leaves *out_accounts empty.
 */
config_result config_load_accounts(config_accounts *out_accounts);

/*
 * Frees the accounts' storage, resets the struct to empty,
 * and is safe to call on an already-empty struct.
 */
void config_accounts_free(config_accounts *accounts);

/* Returns a short static description of `result`; do not free it. */
const char *config_result_message(config_result result);

#endif
