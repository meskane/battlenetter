#include "config.h"

#include <stdio.h>

int main(void)
{
    config_accounts accounts;

    config_result result = config_load_accounts(&accounts);
    if (result != CONFIG_OK)
    {
        fprintf(stderr, "Could not load saved accounts: %s\n",
                config_result_message(result));
        return 1;
    }

    for (size_t i = 0; i < accounts.count; i++)
    {
        puts(accounts.names[i]);
    }

    config_accounts_free(&accounts);
    return 0;
}
