#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 1000

// Giả định cấu trúc Node và mảng Hash Table (điều chỉnh cho khớp với file gốc)
typedef struct Node {
    char word[100];
    int count;
    struct Node *next;
} Node;

// Các biến/hàm đã được định nghĩa ở chỗ khác trong file của bạn
extern Node* hashtable[TABLE_SIZE];
extern int hash_function(char *str); 

// Hàm tra cứu và thêm từ vào bảng băm
Node* lookup(char *target_word) {
    int index = hash_function(target_word) % TABLE_SIZE;
    
    Node *current = hashtable[index];
    while (current != NULL) {
        if (strcmp(current->word, target_word) == 0) {
            return current;
        }
        current = current->next;
    }
    
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) return NULL;
    
    strcpy(new_node->word, target_word);
    new_node->count = 0;
    
    new_node->next = hashtable[index];
    hashtable[index] = new_node;
    
    return new_node;
}

// Hàm dọn dẹp toàn bộ bộ nhớ của bảng băm
void cleartable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node *current = hashtable[i];
        while (current != NULL) {
            Node *temp = current;
            current = current->next;
            free(temp);
        }
        hashtable[i] = NULL;
    }
}
