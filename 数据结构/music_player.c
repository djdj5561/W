#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 100
#define MAX_ARTIST_LEN 100
#define MAX_ALBUM_LEN 100
#define INPUT_LEN 256

typedef struct {
    char name[MAX_NAME_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
} Song;

typedef struct ListNode {
    Song song;
    struct ListNode *next;
} ListNode;

typedef struct QueueNode {
    Song song;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
    size_t size;
} Queue;

typedef struct StackNode {
    Song song;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
    size_t size;
} Stack;

static void trimNewline(char *text) {
    text[strcspn(text, "\r\n")] = '\0';
}

static int readLine(const char *prompt, char *buffer, size_t capacity) {
    printf("%s", prompt);
    if (fgets(buffer, (int)capacity, stdin) == NULL) return 0;
    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    }
    trimNewline(buffer);
    return 1;
}

static int readMenuChoice(void) {
    char input[INPUT_LEN];
    char *end;
    long value;
    if (!readLine("请选择：", input, sizeof(input))) return 0;
    value = strtol(input, &end, 10);
    while (*end == ' ' || *end == '\t') end++;
    if (end == input || *end != '\0' || value < 0 || value > 99) {
        puts("请输入有效的数字选项。");
        return -1;
    }
    return (int)value;
}

static ListNode *createListNode(Song song) {
    ListNode *node = (ListNode *)malloc(sizeof(*node));
    if (node == NULL) return NULL;
    node->song = song;
    node->next = NULL;
    return node;
}

static void addSongToList(ListNode **head, Song song) {
    ListNode *node = createListNode(song);
    ListNode *current;
    if (node == NULL) {
        puts("内存分配失败，歌曲未添加。");
        return;
    }
    if (*head == NULL) {
        *head = node;
    } else {
        current = *head;
        while (current->next != NULL) current = current->next;
        current->next = node;
    }
    printf("歌曲“%s”添加成功。\n", song.name);
}

static ListNode *findSongInList(ListNode *head, const char *name) {
    while (head != NULL) {
        if (strcmp(head->song.name, name) == 0) return head;
        head = head->next;
    }
    return NULL;
}

static int deleteSongFromList(ListNode **head, const char *name) {
    ListNode *current = *head;
    ListNode *previous = NULL;
    while (current != NULL && strcmp(current->song.name, name) != 0) {
        previous = current;
        current = current->next;
    }
    if (current == NULL) return 0;
    if (previous == NULL) *head = current->next;
    else previous->next = current->next;
    free(current);
    return 1;
}

static void displayAllSongs(const ListNode *head) {
    size_t index = 1;
    if (head == NULL) {
        puts("歌曲列表为空。");
        return;
    }
    printf("\n%-5s %-30s %-24s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    puts("------------------------------------------------------------------------------------------");
    while (head != NULL) {
        printf("%-5zu %-30s %-24s %-30s\n", index++, head->song.name,
               head->song.artist, head->song.album);
        head = head->next;
    }
}

static void sortSongsByName(ListNode *head) {
    int swapped;
    ListNode *last = NULL;
    if (head == NULL) return;
    do {
        ListNode *current = head;
        swapped = 0;
        while (current->next != last) {
            if (strcmp(current->song.name, current->next->song.name) > 0) {
                Song temp = current->song;
                current->song = current->next->song;
                current->next->song = temp;
                swapped = 1;
            }
            current = current->next;
        }
        last = current;
    } while (swapped);
    puts("歌曲已按名称排序。");
}

static void clearSongList(ListNode **head) {
    while (*head != NULL) {
        ListNode *temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

static void initQueue(Queue *queue) {
    queue->front = queue->rear = NULL;
    queue->size = 0;
}

static int enqueue(Queue *queue, Song song) {
    QueueNode *node = (QueueNode *)malloc(sizeof(*node));
    if (node == NULL) return 0;
    node->song = song;
    node->next = NULL;
    if (queue->rear == NULL) queue->front = queue->rear = node;
    else {
        queue->rear->next = node;
        queue->rear = node;
    }
    queue->size++;
    return 1;
}

static int dequeue(Queue *queue, Song *song) {
    QueueNode *node;
    if (queue->front == NULL) return 0;
    node = queue->front;
    *song = node->song;
    queue->front = node->next;
    if (queue->front == NULL) queue->rear = NULL;
    free(node);
    queue->size--;
    return 1;
}

static void displayQueue(const Queue *queue) {
    const QueueNode *node = queue->front;
    size_t index = 1;
    if (node == NULL) {
        puts("播放队列为空。");
        return;
    }
    printf("\n%-5s %-30s %-24s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    while (node != NULL) {
        printf("%-5zu %-30s %-24s %-30s\n", index++, node->song.name,
               node->song.artist, node->song.album);
        node = node->next;
    }
    printf("队列中共有 %zu 首歌曲。\n", queue->size);
}

static void clearQueue(Queue *queue) {
    Song ignored;
    while (dequeue(queue, &ignored)) {}
}

static void initStack(Stack *stack) {
    stack->top = NULL;
    stack->size = 0;
}

static int push(Stack *stack, Song song) {
    StackNode *node = (StackNode *)malloc(sizeof(*node));
    if (node == NULL) return 0;
    node->song = song;
    node->next = stack->top;
    stack->top = node;
    stack->size++;
    return 1;
}

static int pop(Stack *stack, Song *song) {
    StackNode *node;
    if (stack->top == NULL) return 0;
    node = stack->top;
    *song = node->song;
    stack->top = node->next;
    free(node);
    stack->size--;
    return 1;
}

static void displayHistory(const Stack *stack) {
    const StackNode *node = stack->top;
    size_t index = 1;
    if (node == NULL) {
        puts("播放历史为空。");
        return;
    }
    puts("\n播放历史（最近播放的歌曲在前）：");
    while (node != NULL) {
        printf("%zu. %s - %s（%s）\n", index++, node->song.name,
               node->song.artist, node->song.album);
        node = node->next;
    }
}

static void clearStack(Stack *stack) {
    Song ignored;
    while (pop(stack, &ignored)) {}
}

static int readSong(Song *song) {
    return readLine("歌曲名称：", song->name, sizeof(song->name)) && song->name[0] != '\0' &&
           readLine("歌手：", song->artist, sizeof(song->artist)) &&
           readLine("专辑：", song->album, sizeof(song->album));
}

static size_t getSongCount(const ListNode *head) {
    size_t count = 0;
    while (head != NULL) { count++; head = head->next; }
    return count;
}

static void addSongMenu(ListNode **head) {
    Song song;
    if (readSong(&song)) addSongToList(head, song);
    else puts("歌曲名称不能为空，或输入已结束。");
}

static void searchSongMenu(ListNode *head) {
    char name[MAX_NAME_LEN];
    ListNode *song;
    if (!readLine("输入要查找的歌曲名称：", name, sizeof(name))) return;
    song = findSongInList(head, name);
    if (song == NULL) puts("没有找到该歌曲。");
    else printf("名称：%s\n歌手：%s\n专辑：%s\n", song->song.name, song->song.artist, song->song.album);
}

static void deleteSongMenu(ListNode **head) {
    char name[MAX_NAME_LEN];
    if (!readLine("输入要删除的歌曲名称：", name, sizeof(name))) return;
    puts(deleteSongFromList(head, name) ? "删除成功。" : "没有找到该歌曲。");
}

static void modifySongMenu(ListNode *head) {
    char name[MAX_NAME_LEN], value[INPUT_LEN];
    ListNode *song;
    if (!readLine("输入要修改的歌曲名称：", name, sizeof(name))) return;
    song = findSongInList(head, name);
    if (song == NULL) { puts("没有找到该歌曲。"); return; }
    printf("名称：%s\n", song->song.name);
    if (readLine("新名称（回车保持不变）：", value, sizeof(value)) && value[0] != '\0')
        snprintf(song->song.name, sizeof(song->song.name), "%s", value);
    printf("歌手：%s\n", song->song.artist);
    if (readLine("新歌手（回车保持不变）：", value, sizeof(value)) && value[0] != '\0')
        snprintf(song->song.artist, sizeof(song->song.artist), "%s", value);
    printf("专辑：%s\n", song->song.album);
    if (readLine("新专辑（回车保持不变）：", value, sizeof(value)) && value[0] != '\0')
        snprintf(song->song.album, sizeof(song->song.album), "%s", value);
    puts("修改成功。");
}

static void queueSongMenu(ListNode *head, Queue *queue) {
    char name[MAX_NAME_LEN];
    ListNode *song;
    if (!readLine("输入要加入播放队列的歌曲名称：", name, sizeof(name))) return;
    song = findSongInList(head, name);
    if (song == NULL) puts("没有找到该歌曲。");
    else if (enqueue(queue, song->song)) printf("“%s”已加入播放队列。\n", song->song.name);
    else puts("内存分配失败，未加入队列。");
}

static void playNext(Queue *queue, Stack *history) {
    Song song;
    if (!dequeue(queue, &song)) { puts("播放队列为空，请先添加歌曲。"); return; }
    printf("正在播放：%s - %s（%s）\n", song.name, song.artist, song.album);
    if (!push(history, song)) puts("提示：播放历史保存失败（内存不足）。");
}

static void chooseRandomSong(ListNode *head, Queue *queue) {
    size_t count = getSongCount(head), target;
    ListNode *node = head;
    if (count == 0) { puts("歌曲列表为空。"); return; }
    target = (size_t)rand() % count;
    while (target-- > 0) node = node->next;
    if (enqueue(queue, node->song)) printf("随机选中“%s”，已加入播放队列。\n", node->song.name);
    else puts("内存分配失败，未加入队列。");
}

static void printMenu(void) {
    puts("\n========== 简易音乐播放器 ==========");
    puts("1. 添加歌曲       2. 显示歌曲列表");
    puts("3. 查找歌曲       4. 删除歌曲");
    puts("5. 修改歌曲       6. 按名称排序");
    puts("7. 加入播放队列   8. 查看播放队列");
    puts("9. 播放下一首     10. 随机选歌并加入队列");
    puts("11. 查看播放历史  12. 清空播放队列");
    puts("0. 退出");
}

int main(void) {
    ListNode *songs = NULL;
    Queue queue;
    Stack history;
    int choice;
    initQueue(&queue);
    initStack(&history);
    srand((unsigned int)time(NULL));
    for (;;) {
        printMenu();
        choice = readMenuChoice();
        if (choice == 0) break;
        switch (choice) {
            case 1: addSongMenu(&songs); break;
            case 2: displayAllSongs(songs); break;
            case 3: searchSongMenu(songs); break;
            case 4: deleteSongMenu(&songs); break;
            case 5: modifySongMenu(songs); break;
            case 6: sortSongsByName(songs); break;
            case 7: queueSongMenu(songs, &queue); break;
            case 8: displayQueue(&queue); break;
            case 9: playNext(&queue, &history); break;
            case 10: chooseRandomSong(songs, &queue); break;
            case 11: displayHistory(&history); break;
            case 12: clearQueue(&queue); puts("播放队列已清空。"); break;
            default: puts("没有这个选项，请重新选择。"); break;
        }
    }
    clearSongList(&songs);
    clearQueue(&queue);
    clearStack(&history);
    puts("播放器已退出，动态内存已释放。");
    return 0;
}
