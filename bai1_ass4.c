#include <stdio.h>
#include <stdlib.h>

// Định nghĩa cấu trúc node theo đề bài
struct node {
    int data;
    struct node* next;
};

// (a) Hàm hiển thị tất cả các phần tử trong danh sách
void display(struct node* head) {
    struct node* current = head;
    printf("Danh sach hien tai: ");
    if (current == NULL) {
        printf("Rong\n");
        return;
    }
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next; // Di chuyển sang node tiếp theo
    }
    printf("NULL\n");
}

// (b) Hàm thêm một phần tử vào CUỐI danh sách (add to the end)
struct node* addback(struct node* head, int data) {
    // Cấp phát bộ nhớ cho node mới
    struct node* newNode = (struct node*)malloc(sizeof(struct node));
    newNode->data = data;
    newNode->next = NULL; // Vì thêm vào cuối nên next trỏ tới NULL

    // Nếu danh sách đang rỗng, node mới chính là head
    if (head == NULL) {
        return newNode;
    }

    // Dùng con trỏ current để duyệt tìm node cuối cùng
    struct node* current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    
    // Nối node cuối cùng với node mới
    current->next = newNode;
    
    return head; // Trả về head ban đầu (không thay đổi)
}

// (c) Hàm tìm kiếm phần tử có giá trị data cho trước
struct node* find(struct node* head, int data) {
    struct node* current = head;
    while (current != NULL) {
        if (current->data == data) {
            return current; // Tìm thấy, trả về con trỏ tới node đó
        }
        current = current->next;
    }
    return NULL; // Không tìm thấy, trả về NULL
}

// (d) Hàm xóa một node cụ thể (được trỏ bởi pelement)
struct node* delnode(struct node* head, struct node* pelement) {
    // Nếu danh sách rỗng hoặc node cần xóa không tồn tại
    if (head == NULL || pelement == NULL) {
        return head;
    }

    // Trường hợp 1: Node cần xóa chính là phần tử đầu tiên (head)
    if (head == pelement) {
        struct node* newHead = head->next; // Giữ lại phần tử thứ 2
        free(head);                        // Giải phóng head cũ
        return newHead;                    // Trả về head mới
    }

    // Trường hợp 2: Node cần xóa nằm ở giữa hoặc cuối danh sách
    struct node* current = head;
    // Tìm node đứng NGAY TRƯỚC node cần xóa
    while (current != NULL && current->next != pelement) {
        current = current->next;
    }

    // Nếu tìm thấy node đứng trước pelement
    if (current != NULL) {
        // Bỏ qua pelement, nối node hiện tại với node đứng sau pelement
        current->next = pelement->next;
        free(pelement); // Giải phóng bộ nhớ của pelement
    }

    return head; // Trả về head ban đầu
}

// (e) Hàm xóa toàn bộ danh sách, giải phóng bộ nhớ
void freelist(struct node* head) {
    struct node* current = head;
    struct node* nextNode;

    while (current != NULL) {
        nextNode = current->next; // Lưu lại con trỏ tới node tiếp theo TRƯỚC KHI xóa
        free(current);            // Giải phóng node hiện tại
        current = nextNode;       // Di chuyển tới node tiếp theo
    }
    printf("Da giai phong toan bo danh sach.\n");
}

// (f) Hàm main để test (viết test code)
int main() {
    struct node* head = NULL; // Khởi tạo danh sách rỗng

    printf("--- TEST THEM PHAN TU (addback) ---\n");
    head = addback(head, 10);
    head = addback(head, 20);
    head = addback(head, 30);
    head = addback(head, 40);
    
    // Test display
    display(head);

    printf("\n--- TEST TIM KIEM (find) ---\n");
    struct node* target = find(head, 30);
    if (target != NULL) {
        printf("Tim thay node co gia tri: %d\n", target->data);
    } else {
        printf("Khong tim thay node.\n");
    }

    printf("\n--- TEST XOA PHAN TU (delnode) ---\n");
    printf("1. Xoa phan tu 30 (o giua):\n");
    head = delnode(head, target); // Xóa node 30 tìm được ở trên
    display(head);

    printf("2. Xoa phan tu 10 (la head):\n");
    struct node* headTarget = find(head, 10);
    head = delnode(head, headTarget);
    display(head);

    printf("\n--- TEST GIAI PHONG BO NHO (freelist) ---\n");
    freelist(head);
    head = NULL; // Sau khi giải phóng, cập nhật head về NULL để an toàn
    display(head);

    return 0;
}
