#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    struct Node *left;
    struct Node *right;
    int height;
    int size;
    char name[];
} Node;

/* AVL tree helpers */

static int height(Node *n) {
    return n ? n->height : 0;
}

static int size(Node *n) {
    return n ? n->size : 0;
}

static void update(Node *n) {
    int hl = height(n->left);
    int hr = height(n->right);

    n->height = 1 + (hl > hr ? hl : hr);
    n->size = 1 + size(n->left) + size(n->right);
}

static int balance(Node *n) {
    return height(n->left) - height(n->right);
}

static Node *rotate_right(Node *y) {
    Node *x = y->left;
    Node *t = x->right;

    x->right = y;
    y->left = t;

    update(y);
    update(x);

    return x;
}

static Node *rotate_left(Node *x) {
    Node *y = x->right;
    Node *t = y->left;

    y->left = x;
    x->right = t;

    update(x);
    update(y);

    return y;
}

static Node *rebalance(Node *n) {
    if (!n) return NULL;

    update(n);

    int b = balance(n);

    if (b > 1) {
        if (balance(n->left) < 0)
            n->left = rotate_left(n->left);

        return rotate_right(n);
    }

    if (b < -1) {
        if (balance(n->right) > 0)
            n->right = rotate_right(n->right);

        return rotate_left(n);
    }

    return n;
}

/* Insert at the end, preserving seating order. */

static Node *insert(Node *root, Node *new_node) {
    if (!root) return new_node;

    root->right = insert(root->right, new_node);

    return rebalance(root);
}

/* Find guest by zero-based position. */


/* Extract the smallest node from a subtree. */

static Node *extract_min(Node *root, Node **minimum) {
    if (!root->left) {
        *minimum = root;
        return root->right;
    }

    root->left = extract_min(root->left, minimum);

    return rebalance(root);
}

/* Delete guest at zero-based position. */

static Node *delete_at(Node *root, int position, Node **removed) {
    int left_size = size(root->left);

    if (position < left_size) {
        root->left = delete_at(root->left, position, removed);
    } else if (position > left_size) {
        root->right = delete_at(
            root->right,
            position - left_size - 1,
            removed
        );
    } else {
        *removed = root;

        Node *left = root->left;
        Node *right = root->right;

        if (!right) return left;
        if (!left) return right;

        Node *successor = NULL;

        right = extract_min(right, &successor);

        successor->left = left;
        successor->right = right;

        return rebalance(successor);
    }

    return rebalance(root);
}

/* Create one node and store its name in the same allocation. */

static Node *create_node(const char *name) {
    size_t len = strlen(name);

    Node *n = malloc(sizeof(Node) + len + 1);

    if (!n) return NULL;

    n->left = NULL;
    n->right = NULL;
    n->height = 1;
    n->size = 1;

    memcpy(n->name, name, len + 1);

    return n;
}

/* Free every remaining node. */

static void free_tree(Node *root) {
    if (!root) return;

    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

/* Read guests from standard input. */

static int read_guests(Node **result) {
    Node *root = NULL;
    char line[256];

    while (fgets(line, sizeof(line), stdin)) {
        size_t len = strlen(line);

        if (len > 0 && line[len - 1] == '\n')
            line[--len] = '\0';

        if (len > 0 && line[len - 1] == '\r')
            line[--len] = '\0';

        if (!strchr(line, '\n') && !feof(stdin) &&
            len == sizeof(line) - 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            free_tree(root);
            return 0;
        }

        if (len == 0)
            continue;

        Node *guest = create_node(line);

        if (!guest) {
            free_tree(root);
            return 0;
        }

        root = insert(root, guest);
    }

    if (ferror(stdin)) {
        free_tree(root);
        return 0;
    }

    *result = root;
    return 1;
}

/* Validate k without integer overflow. */

static int parse_k(const char *s, long long *out) {
    if (*s == '\0') return 0;

    long long v = 0;

    for (; *s; s++) {
        if (*s < '0' || *s > '9')
            return 0;

        int digit = *s - '0';

        if (v > (2000000000LL - digit) / 10)
            return 0;

        v = v * 10 + digit;
    }

    if (v < 1) return 0;

    *out = v;
    return 1;
}

/* Main Josephus simulation. */

int main(int argc, char **argv) {
    long long k;

    if (argc != 2 || !parse_k(argv[1], &k)) {
        fprintf(stderr, "usage: ./pie k  (k >= 1)\n");
        return 1;
    }

    Node *root = NULL;

    if (!read_guests(&root)) {
        fprintf(stderr, "error reading guests or allocating memory\n");
        return 1;
    }

    if (!root) {
        printf("no guests: more pie for the cook.\n");
        return 0;
    }

    long long current = 0;

    while (size(root) > 1) {
        long long count = size(root);

        long long offset = (k - 1) % count;
        long long position = (current + offset) % count;

        Node *removed = NULL;

        root = delete_at(root, (int)position, &removed);

        printf("couch: %s\n", removed->name);

        free(removed);

        current = position % (count - 1);
    }

    printf("last slice: %s\n", root->name);

    free_tree(root);

    return 0;
}
