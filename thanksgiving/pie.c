
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct guest {
    struct guest *left;
    struct guest *right;
    uint32_t count;
    char name[];
};

static int usage(void)
{
    fputs("usage: ./pie k (k >= 1)\n", stderr);
    return 1;
}

static int parse_k(const char *s, uint64_t *k)
{
    uint64_t v = 0;
    if (*s == '\0')
        return 0;
    for (; *s != '\0'; s++) {
        if (*s < '0' || *s > '9')
            return 0;
        v = v * 10 + (uint64_t)(*s - '0');
        if (v > 2000000000u)
            return 0;
    }
    if (v < 1)
        return 0;
    *k = v;
    return 1;
}

static uint32_t seated(const struct guest *g)
{
    return g != NULL ? g->count : 0;
}

static void free_list(struct guest *g)
{
    while (g != NULL) {
        struct guest *next = g->right;
        free(g);
        g = next;
    }
}

static void free_tree(struct guest *g)
{
    if (g == NULL)
        return;
    free_tree(g->left);
    free_tree(g->right);
    free(g);
}

static int read_guests(struct guest **head, uint32_t *n)
{
    char line[4096];
    struct guest *first = NULL;
    struct guest *tail = NULL;
    uint32_t count = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] != '\n' && !feof(stdin)) {
            int c;
            while ((c = getchar()) != EOF && c != '\n')
                ;
        }
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
            len--;
        if (len == 0)
            continue;

        struct guest *g = malloc(offsetof(struct guest, name) + len + 1);
        if (g == NULL) {
            free_list(first);
            return -1;
        }
        memcpy(g->name, line, len);
        g->name[len] = '\0';
        g->left = NULL;
        g->right = NULL;
        g->count = 1;

        if (tail != NULL)
            tail->right = g;
        else
            first = g;
        tail = g;
        count++;
    }
    *head = first;
    *n = count;
    return 0;
}

static struct guest *build(struct guest **cur, uint32_t n)
{
    if (n == 0)
        return NULL;
    struct guest *left = build(cur, n / 2);
    struct guest *root = *cur;
    *cur = root->right;
    root->left = left;
    root->right = build(cur, n - n / 2 - 1);
    root->count = n;
    return root;
}

static struct guest *take(struct guest *g, uint32_t idx)
{
    for (;;) {
        uint32_t lc = seated(g->left);
        uint32_t here = g->count - lc - seated(g->right);
        g->count--;
        if (idx < lc) {
            g = g->left;
        } else if (here == 1 && idx == lc) {
            return g;
        } else {
            idx -= lc + here;
            g = g->right;
        }
    }
}

int main(int argc, char *argv[])
{
    uint64_t k;
    if (argc != 2 || !parse_k(argv[1], &k))
        return usage();

    setvbuf(stdout, NULL, _IOFBF, 1 << 16);

    struct guest *head;
    uint32_t n;
    if (read_guests(&head, &n) != 0) {
        fputs("pie: out of memory\n", stderr);
        return 1;
    }
    if (n == 0) {
        puts("no guests: more pie for the cook");
        return 0;
    }

    struct guest *cur = head;
    struct guest *root = build(&cur, n);

    uint64_t m = n;
    uint64_t start = 0;
    while (m > 1) {
        uint64_t idx = (start + (k - 1) % m) % m;
        struct guest *g = take(root, (uint32_t)idx);
        fputs("couch: ", stdout);
        fputs(g->name, stdout);
        putchar('\n');
        m--;
        start = (idx == m) ? 0 : idx;
    }
    struct guest *last = take(root, 0);
    fputs("last slice: ", stdout);
    fputs(last->name, stdout);
    putchar('\n');

    free_tree(root);
    return 0;
}