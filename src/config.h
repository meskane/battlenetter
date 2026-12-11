#ifndef BATTLENETTER_CONFIG_H
#define BATTLENETTER_CONFIG_H

#include <stddef.h>

/*
 * Reads %APPDATA%\Battle.net\Battle.net.config into a NUL-terminated heap buffer.
 *
 * Returns 0 on success; the caller owns *out_data and must free() it.
 * On failure, returns nonzero and sets *out_data to NULL and *out_size to 0.
 */
int config_read(char **out_data, size_t *out_size);

#endif
