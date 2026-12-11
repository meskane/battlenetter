#include "config.h"
#include "cJSON.h"

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define MAX_FILE_SIZE (1024 * 1024)

static config_result read_handle(HANDLE file, char **out_data, size_t *out_size)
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
    *out_size = size;
    return CONFIG_OK;
}

static config_result read_file(const wchar_t *path, char **out_data, size_t *out_size)
{
    *out_data = NULL;
    *out_size = 0;

    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
    {
        return CONFIG_ERR_OPEN;
    }

    config_result result = read_handle(file, out_data, out_size);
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

config_result config_read(char **out_data, size_t *out_size)
{
    wchar_t *path = config_path();
    if (path == NULL)
    {
        return CONFIG_ERR_PATH;
    }

    config_result result = read_file(path, out_data, out_size);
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

config_result config_load_accounts(void)
{
    char *data = NULL;
    size_t size = 0;

    config_result result = config_read(&data, &size);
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

    printf("%s\n", names->valuestring);
    cJSON_Delete(root);
    return CONFIG_OK;
}
