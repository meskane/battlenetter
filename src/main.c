#include "config.h"

#include <stdio.h>

int main(void)
{
    config_result result = config_load_accounts();
    if (result != CONFIG_OK)
    {
        fprintf(stderr, "Could not read the Battle.net config: %s\n",
                config_result_message(result));
        return 1;
    }

    return 0;
}
