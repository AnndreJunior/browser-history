#ifndef __browser_history__h
#define __browser_history__h

typedef struct _History History;
typedef struct _HistoryElement HistoryElement;

History *define_browser_history();
int add_new_url(History *history, char *url);
int remove_latest_url(History *history, char *url);
void show_history(History *history);
void show_latest_url(History *history);
void clean_history(History *history);
void clean_history_memory(History *history);

#endif