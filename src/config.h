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

/*
 * Reads %APPDATA%\Battle.net\Battle.net.config into a NUL-terminated heap buffer.
 *
 * Returns CONFIG_OK on success; the caller owns *out_data and must free() it.
 * On failure, returns an error code and sets *out_data to NULL and *out_size to 0.
 */
config_result config_read(char **out_data, size_t *out_size);

/* Loads and prints the saved account names. Temporary: will return them in step 3. */
config_result config_load_accounts(void);

/* Returns a short static description of `result`; do not free it. */
const char *config_result_message(config_result result);

#endif
