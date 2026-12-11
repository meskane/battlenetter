#include "config.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    char *config_data;
    size_t config_size;

    config_result result = config_read(&config_data, &config_size);
    if (result != CONFIG_OK)
    {
        fprintf(stderr, "Could not read the Battle.net config: %s\n",
                config_result_message(result));
        return 1;
    }
    printf("Read %zu bytes successfully.\n", config_size);

    free(config_data);
    return 0;
}
