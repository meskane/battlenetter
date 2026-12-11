#include "config.h"
#include "cJSON.h"

#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_FILE_SIZE (1024 * 1024)

static config_result read_handle(HANDLE file, char **out_data)
{
    LARGE_INTEGER file_size;
    if (!GetFileSizeEx(file, &file_size))
    {
        return CONFIG_ERR_SIZE;
    }

    if (file_size.QuadPart <= 0 || file_size.QuadPart > MAX_FILE_SIZE)
    {
        return CONFIG_ERR_SIZE;
    }
    size_t size = (size_t)file_size.QuadPart;

    char *data = malloc(size + 1);
    if (data == NULL)
    {
        return CONFIG_ERR_MEMORY;
    }

    DWORD bytes_read = 0;
    if (!ReadFile(file, data, (DWORD)size, &bytes_read, NULL) || bytes_read != size)
    {
        free(data);
        return CONFIG_ERR_READ;
    }

    data[size] = '\0';
    *out_data = data;
    return CONFIG_OK;
}

static config_result read_file(const wchar_t *path, char **out_data)
{
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
    {
        return CONFIG_ERR_OPEN;
    }

    config_result result = read_handle(file, out_data);
    CloseHandle(file);
    return result;
}

static wchar_t *config_path(void)
{
    const wchar_t *path_template = L"%APPDATA%\\Battle.net\\Battle.net.config";

    DWORD length = ExpandEnvironmentStringsW(path_template, NULL, 0);
    if (length == 0)
    {
        return NULL;
    }

    wchar_t *path = malloc(length * sizeof(wchar_t));
    if (path == NULL)
    {
        return NULL;
    }

    if (ExpandEnvironmentStringsW(path_template, path, length) != length || path[0] == L'%')
    {
        free(path);
        return NULL;
    }

    return path;
}

/*
 * Reads the Battle.net config into a NUL-terminated heap buffer.
 * On success the caller owns *out_data and must free() it; on failure
 * returns an error code with *out_data NULL.
 */
static config_result config_read(char **out_data)
{
    *out_data = NULL;

    wchar_t *path = config_path();
    if (path == NULL)
    {
        return CONFIG_ERR_PATH;
    }

    config_result result = read_file(path, out_data);
    free(path);
    return result;
}

const char *config_result_message(config_result result)
{
    switch (result)
    {
    case CONFIG_OK:
        return "success";
    case CONFIG_ERR_PATH:
        return "could not determine the config path (is APPDATA set?)";
    case CONFIG_ERR_OPEN:
        return "could not open the config file (is Battle.net installed?)";
    case CONFIG_ERR_SIZE:
        return "config file is empty or too large";
    case CONFIG_ERR_MEMORY:
        return "out of memory";
    case CONFIG_ERR_READ:
        return "could not read the config file";
    case CONFIG_ERR_PARSE:
        return "config file is not valid JSON";
    case CONFIG_ERR_FORMAT:
        return "config file does not contain the saved accounts list";
    }
    return "unknown error";
}

static config_result split_accounts(const char *list, config_accounts *out_accounts)
{
    size_t slots = 1;
    for (const char *p = list; *p != '\0'; p++)
    {
        if (*p == ',')
        {
            slots++;
        }
    }

    out_accounts->buffer = _strdup(list);
    out_accounts->names = malloc(slots * sizeof *out_accounts->names);
    if (out_accounts->buffer == NULL || out_accounts->names == NULL)
    {
        config_accounts_free(out_accounts);
        return CONFIG_ERR_MEMORY;
    }

    for (char *name = strtok(out_accounts->buffer, ","); name != NULL; name = strtok(NULL, ","))
    {
        out_accounts->names[out_accounts->count++] = name;
    }

    return CONFIG_OK;
}

config_result config_load_accounts(config_accounts *out_accounts)
{
    out_accounts->buffer = NULL;
    out_accounts->names = NULL;
    out_accounts->count = 0;

    char *data = NULL;

    config_result result = config_read(&data);
    if (result != CONFIG_OK)
    {
        return result;
    }

    cJSON *root = cJSON_Parse(data);
    free(data);
    if (root == NULL)
    {
        return CONFIG_ERR_PARSE;
    }

    cJSON *client = cJSON_GetObjectItemCaseSensitive(root, "Client");
    cJSON *names = cJSON_GetObjectItemCaseSensitive(client, "SavedAccountNames");
    if (!cJSON_IsString(names))
    {
        cJSON_Delete(root);
        return CONFIG_ERR_FORMAT;
    }

    result = split_accounts(names->valuestring, out_accounts);
    cJSON_Delete(root);
    return result;
}

void config_accounts_free(config_accounts *accounts)
{
    free(accounts->buffer);
    free(accounts->names);
    accounts->buffer = NULL;
    accounts->names = NULL;
    accounts->count = 0;
}
