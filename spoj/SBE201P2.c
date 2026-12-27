#include <stdio.h>
#include <stdlib.h>

struct node { int val; struct node *next; };
static struct node *head = NULL;
static long long sz = 0;

static void push_front(int v) {
    struct node *t = (struct node *)malloc(sizeof(struct node));
    if (!t) return;
    t->val = v; t->next = head; head = t; sz++;
}
static void insert_at(long long idx, int v) {
    if (idx <= 0 || head == NULL) { push_front(v); return; }
    if (idx >= sz) {
        struct node *cur = head;
        while (cur->next) cur = cur->next;
        struct node *t = (struct node *)malloc(sizeof(struct node));
        if (!t) return;
        t->val = v; t->next = NULL; cur->next = t; sz++;
        return;
    }
    struct node *cur = head;
    for (long long i = 0; i < idx - 1; ++i) cur = cur->next;
    struct node *t = (struct node *)malloc(sizeof(struct node));
    if (!t) return;
    t->val = v; t->next = cur->next; cur->next = t; sz++;
}
static void pop_front(void) {
    if (!head) return;
    struct node *t = head; head = head->next; free(t); sz--;
}
static void erase_at(long long idx) {
    if (!head || idx < 0 || idx >= sz) return;
    if (idx == 0) { pop_front(); return; }
    struct node *cur = head;
    for (long long i = 0; i < idx - 1; ++i) cur = cur->next;
    if (!cur->next) return;
    struct node *t = cur->next; cur->next = t->next; free(t); sz--;
}
static void print_list(void) {
    if (!head) { printf("empty\n"); return; }
    int first = 1;
    for (struct node *cur = head; cur; cur = cur->next) {
        if (!first) printf(" ");
        printf("%d", cur->val);
        first = 0;
    }
    printf("\n");
}
int main(void) {
    char op;
    while (scanf(" %c", &op) == 1) {
        if (op == 'q') break;
        else if (op == 'f') { long long n; if (scanf("%lld", &n) != 1) break; push_front((int)n); print_list(); }
        else if (op == 'i') { long long m, n; if (scanf("%lld %lld", &m, &n) != 2) break; insert_at(m, (int)n); print_list(); }
        else if (op == 'r') { pop_front(); print_list(); }
        else if (op == 'd') { long long m; if (scanf("%lld", &m) != 1) break; erase_at(m); print_list(); }
    }
    while (head) { struct node *nx = head->next; free(head); head = nx; }
    return 0;
}
