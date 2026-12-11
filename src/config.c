#include "config.h"

#include <stdlib.h>
#include <windows.h>

#define MAX_FILE_SIZE (1024 * 1024)

static int read_handle(HANDLE file, char **out_data, size_t *out_size)
{
    LARGE_INTEGER file_size;
    if (!GetFileSizeEx(file, &file_size))
    {
        return 1;
    }

    if (file_size.QuadPart <= 0 || file_size.QuadPart > MAX_FILE_SIZE)
    {
        return 1;
    }
    size_t size = (size_t)file_size.QuadPart;

    char *data = malloc(size + 1);
    if (data == NULL)
    {
        return 1;
    }

    DWORD bytes_read = 0;
    if (!ReadFile(file, data, (DWORD)size, &bytes_read, NULL) || bytes_read != size)
    {
        free(data);
        return 1;
    }

    data[size] = '\0';
    *out_data = data;
    *out_size = size;
    return 0;
}

static int read_file(const wchar_t *path, char **out_data, size_t *out_size)
{
    *out_data = NULL;
    *out_size = 0;

    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
    {
        return 1;
    }

    int result = read_handle(file, out_data, out_size);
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

int config_read(char **out_data, size_t *out_size)
{
    *out_data = NULL;
    *out_size = 0;

    wchar_t *path = config_path();
    if (path == NULL)
    {
        return 1;
    }

    int result = read_file(path, out_data, out_size);
    free(path);
    return result;
}
