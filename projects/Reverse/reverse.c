#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

typedef struct Node {
  char *s;
  struct Node *nxt;
  struct Node *pre;
} Node;

typedef struct LinkedList {
  Node *first;
  Node *last;
  size_t size;
} LinkedList;

LinkedList * init() {
  LinkedList *list = (LinkedList *)malloc(sizeof(LinkedList));
  if (!list) {
    fprintf(stderr, "malloc failed\n");
    exit(1);
  }
  list->first = NULL;
  list->last = NULL;
  list->size = 0;
  return list;
}

void insert(LinkedList *list, Node *tmp) {
  if (list->last) {
    list->last->nxt = tmp;
  } else {
    list->first = tmp;
  }

  list->last = tmp;
  list->size++;
}

void reverse_and_print(LinkedList *list) {
  Node *cur = list->last;
  while (cur != NULL) {
    printf("%s", cur->s);
    cur = cur->pre;
  }
}

void reverse_and_fprint(LinkedList *list, FILE *fout) {
  Node *cur = list->last;
  while (cur != NULL) {
    fprintf(fout, "%s", cur->s);
    cur = cur->pre;
  }
}

int main(int argc, char *argv[]) {
  char *str = NULL;
  size_t len = 0;
  if (argc == 1) {
    LinkedList *list = init();
    while (getline(&str, &len, stdin) != -1) {
      Node *tmp = (Node *)malloc(sizeof(Node));
      if (!tmp) {
	      fprintf(stderr, "malloc failed\n");
	      exit(1);
      }
      tmp->s = strdup(str);
      tmp->nxt = NULL;
      tmp->pre = list->last;
      insert(list, tmp);
    }
    reverse_and_print(list);
  }

  else if (argc == 2 || argc == 3) {
    LinkedList *list = init(); 
    FILE *fin = fopen(argv[1], "r");
    if (!fin) { 
      fprintf(stderr, "reverse: cannot open file '%s'\n", argv[1]);
      exit(1);
    }
    while (getline(&str, &len, fin) != -1) {
      Node *tmp = (Node *)malloc(sizeof(Node));
      if (!tmp) {
	      fprintf(stderr, "malloc failed\n");
   	    exit(1);
      }
      tmp->s = strdup(str);
      tmp->nxt = NULL;
      tmp->pre = list->last;
      insert(list, tmp);
    }
    if (argc == 2) {
      reverse_and_print(list);
    } else {
      //if (strcmp(argv[1], argv[2]) == 0) {
      //fprintf(stderr, "reverse: input and output file must differ\n");
      //exit(1);
      //}
      struct stat in_stat, out_stat;
      stat(argv[1], &in_stat);
      stat(argv[2], &out_stat);
      if (in_stat.st_dev == out_stat.st_dev && in_stat.st_ino == out_stat.st_ino) {
	      fprintf(stderr, "reverse: input and output file must differ\n");
	      exit(1);
      }
      
      FILE *fout = fopen(argv[2], "w");
      if (!fout) {
	      fprintf(stderr, "reverse: cannot open file '%s'\n", argv[2]);
	      exit(1);
      }
      reverse_and_fprint(list, fout);
      fclose(fout);
    }
    fclose(fin);
  }
  
  else {
    fprintf(stderr, "usage: reverse <input> <output>\n");
    exit(1);
  }
  return 0;
}
