#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Giả định cấu trúc Record (điều chỉnh tên biến cho khớp với file gốc của bạn)
typedef struct {
    char firstname[50];
    char lastname[50];
    int age;
} Record;

// Hàm Callback sắp xếp theo First Name
int compare_firstname(const void *pa, const void *pb) {
    const Record *recordA = (const Record *)pa;
    const Record *recordB = (const Record *)pb;
    return strcmp(recordA->firstname, recordB->firstname);
}

// Hàm Callback sắp xếp theo Last Name
int compare_lastname(const void *pa, const void *pb) {
    const Record *recordA = (const Record *)pa;
    const Record *recordB = (const Record *)pb;
    return strcmp(recordA->lastname, recordB->lastname);
}

// Hàm in thông tin nếu tuổi > 20
void isolder(void *data) {
    Record *rec = (Record *)data;
    if (rec->age > 20) {
        printf("Name: %s %s, Age: %d\n", rec->firstname, rec->lastname, rec->age);
    }
}
