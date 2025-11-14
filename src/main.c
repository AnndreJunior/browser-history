#include "browser_history.h"
#include "browser_history_cmd.h"

#include <stdlib.h>
#include <stdio.h>

int main()
{
    History *history = define_browser_history();
    if (history == NULL)
    {
        printf("Erro ao definir o histórico do navegador!\n");
        return 1;
    }

    show_browser_url_cmd(history);
    clean_history_memory(history);

    return 0;
}
