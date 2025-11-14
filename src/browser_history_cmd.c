#include "browser_history_cmd.h"
#include "browser_history.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

typedef void (*BrowserHistoryCmdFunc)(History *);

typedef struct
{
    int command;
    BrowserHistoryCmdFunc func;
} BrowserHistoryCmd;

#pragma region Browser command functions

void cmd_add_url(History *history)
{
    char url[256];
    printf("Url: ");
    scanf("%255s", url);

    int add_url_success = add_new_url(history, url);
    if (!add_url_success)
        printf("Erro ao pesquisar a url %s\n", url);
}

void cmd_show_history(History *history) { show_history(history); }

void cmd_back_history(History *history)
{
    int remove_latest_url_success = remove_latest_url(history, NULL);
    if (remove_latest_url_success)
        show_latest_url(history);
    else
        printf("Erro ao voltar para a página anterior\n");
}

void cmd_clean_history(History *history) { clean_history(history); }

#pragma endregion

void show_browser_url_cmd(History *history)
{
    BrowserHistoryCmd cmd_list[] = {
        {1, cmd_add_url},
        {2, cmd_show_history},
        {3, cmd_back_history},
        {4, cmd_clean_history},
    };
    int cmd_list_length = sizeof(cmd_list) / sizeof(cmd_list[0]);

    int command;
    while (1)
    {
        clean();

        printf("1 - Pesquisar\n");
        printf("2 - Mostrar histórico\n");
        printf("3 - Voltar página\n");
        printf("4 - Limpar histórico\n");
        printf("0 - Sair\n");
        printf("\nSelecione uma opção: ");
        scanf("%d", &command);

        int end_program = command == 0;
        if (end_program)
            break;

        int cmd_found = 0;
        for (int i = 0; i < cmd_list_length; i++)
        {
            int valid_cmd = command == cmd_list[i].command;
            if (valid_cmd)
            {
                clean();
                cmd_list[i].func(history);
                next();
                cmd_found = 1;
                break;
            }
        }

        if (!cmd_found)
        {
            printf("Opção inválida. Tente novamente.\n\n");
            next();
        }
    }
}