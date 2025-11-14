#include "browser_history.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

struct _History
{
    HistoryElement *end;
    int quantity;
};

struct _HistoryElement
{
    char *url;
    HistoryElement *previous;
};

History *define_browser_history()
{
    History *history = (History *)malloc(sizeof(History));

    if (history != NULL)
    {
        history->end = NULL;
        history->quantity = 0;
    }

    return history;
}

int add_new_url(History *history, char *url)
{
    if (history == NULL || url == NULL)
        return 0;

    HistoryElement *history_element = (HistoryElement *)malloc(sizeof(HistoryElement));
    if (history_element == NULL)
        return 0;

    history_element->url = malloc(strlen(url) + 1);
    if (history_element->url == NULL)
    {
        free(history_element);
        return 0;
    }

    strcpy(history_element->url, url);
    history_element->previous = history->end;
    history->end = history_element;
    history->quantity++;

    return 1;
}

int remove_latest_url(History *history, char *url)
{
    if (history == NULL)
        return 0;

    HistoryElement *history_element = history->end;
    if (history_element == NULL)
        return 0;

    history->end = history_element->previous;
    history->quantity--;

    if (url != NULL)
        strcpy(url, history_element->url);

    free(history_element->url);
    free(history_element);

    return 1;
}

void show_history(History *history)
{
    if (history == NULL || history->quantity == 0)
    {
        printf("Histórico vazio\n");
        return;
    }

    HistoryElement *actual = history->end;

    printf("Histórico:\n");
    while (actual != NULL)
    {
        printf("%s\n", actual->url);
        actual = actual->previous;
    }
}

void show_latest_url(History *history)
{
    if (history == NULL || history->quantity == 0)
    {
        printf("Não há site aberto no momento!\n");
        return;
    }

    printf("Site atual: %s\n", history->end->url);
}

void clean_history(History *history)
{
    if (history == NULL)
        return;

    HistoryElement *history_element = history->end;
    if (history_element == NULL)
        return;

    while (history_element != NULL)
    {
        HistoryElement *aux = history_element->previous;
        free(history_element->url);
        free(history_element);
        history_element = aux;
    }

    history->quantity = 0;
    history->end = NULL;
}

void clean_history_memory(History *history)
{
    clean_history(history);
    free(history);
}