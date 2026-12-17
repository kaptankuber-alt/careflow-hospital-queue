/* Hospital Patient Queue Management
   Built only on a queue data structure (linked list, FIFO).
   There are 4 queues: one per priority level (1 critical, 2 serious,
   3 urgent) and one for regular patients. Serving checks them in order. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 50
#define LEVELS 3

typedef struct { int token, level; char name[NAME_LEN]; } Patient;

typedef struct Node { Patient data; struct Node *next; } Node;
typedef struct { Node *front, *rear; int size; } Queue;

/* ---- Queue operations: all O(1) except destroy ---- */
static void q_init(Queue *q) { q->front = q->rear = NULL; q->size = 0; }
static int  q_empty(const Queue *q) { return q->front == NULL; }

static int enqueue(Queue *q, Patient p) {
    Node *n = malloc(sizeof *n);
    if (!n) return 0;
    n->data = p;
    n->next = NULL;
    if (q->rear) q->rear->next = n; else q->front = n;
    q->rear = n;
    q->size++;
    return 1;
}

static int dequeue(Queue *q, Patient *out) {
    if (q_empty(q)) return 0;
    Node *n = q->front;
    *out = n->data;
    q->front = n->next;
    if (!q->front) q->rear = NULL;
    free(n);
    q->size--;
    return 1;
}

static void q_destroy(Queue *q) {
    Patient tmp;
    while (dequeue(q, &tmp)) {}
}

/* ---- Hospital state ---- */
static Queue priority[LEVELS];   /* priority[0] = level 1, ... */
static Queue regular;
static int next_token = 1;

/* ---- Input helpers ---- */
static int read_line(char *buf, int size) {
    if (!fgets(buf, size, stdin)) return 0;
    if (!strchr(buf, '\n')) {            /* discard overflow */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

static int read_int(const char *prompt, int min, int max) {
    char buf[32], *end;
    for (;;) {
        printf("%s", prompt);
        if (!read_line(buf, sizeof buf)) return min == 1 && max == 5 ? 5 : min;
        long v = strtol(buf, &end, 10);
        if (end != buf && *end == '\0' && v >= min && v <= max) return (int)v;
        printf("Enter a number from %d to %d.\n", min, max);
    }
}

static int read_name(Patient *p) {
    do {
        printf("Patient name: ");
        if (!read_line(p->name, NAME_LEN)) return 0;
    } while (p->name[0] == '\0');
    return 1;
}

/* ---- Actions ---- */
static void add_patient(int is_priority) {
    Patient p = {0};
    if (!read_name(&p)) return;
    if (is_priority)
        p.level = read_int("Level (1 = critical, 2 = serious, 3 = urgent): ", 1, LEVELS);
    p.token = next_token++;
    Queue *q = is_priority ? &priority[p.level - 1] : &regular;
    if (!enqueue(q, p)) { puts("Out of memory."); next_token--; return; }
    printf("Added with token %d.\n", p.token);
}

static void serve_next(void) {
    Patient p;
    for (int i = 0; i < LEVELS; i++) {
        if (dequeue(&priority[i], &p)) {
            printf("Now serving token %d: %s (priority level %d)\n", p.token, p.name, p.level);
            return;
        }
    }
    if (dequeue(&regular, &p))
        printf("Now serving token %d: %s (regular)\n", p.token, p.name);
    else
        puts("No patients waiting.");
}

static void show_queue(const char *title, const Queue *q, int with_level) {
    printf("%s (%d)\n", title, q->size);
    for (const Node *n = q->front; n; n = n->next) {
        if (with_level) printf("  token %d  level %d  %s\n", n->data.token, n->data.level, n->data.name);
        else            printf("  token %d  %s\n", n->data.token, n->data.name);
    }
}

static void show(void) {
    puts("");
    show_queue("Level 1 - critical", &priority[0], 1);
    show_queue("Level 2 - serious",  &priority[1], 1);
    show_queue("Level 3 - urgent",   &priority[2], 1);
    show_queue("Regular queue",      &regular,     0);
}

int main(void) {
    for (int i = 0; i < LEVELS; i++) q_init(&priority[i]);
    q_init(&regular);

    int running = 1;
    while (running) {
        puts("\n1. Add regular patient\n2. Add priority patient\n3. Serve next patient\n4. Show queues\n5. Exit");
        switch (read_int("Choice: ", 1, 5)) {
            case 1: add_patient(0); break;
            case 2: add_patient(1); break;
            case 3: serve_next(); break;
            case 4: show(); break;
            default: running = 0;
        }
    }
    for (int i = 0; i < LEVELS; i++) q_destroy(&priority[i]);
    q_destroy(&regular);
    return 0;
}
