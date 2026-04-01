#include <stdio.h>
#include <stdlib.h>

// Định nghĩa cấu trúc node của cây nhị phân theo đề bài
struct tnode {
    int data;
    struct tnode* left;
    struct tnode* right;
};

// (a) Hàm cấp phát bộ nhớ cho một node mới
struct tnode* talloc(int data) {
    // Dùng malloc để xin cấp phát vùng nhớ
    struct tnode* newNode = (struct tnode*)malloc(sizeof(struct tnode));
    if (newNode != NULL) {
        newNode->data = data;
        newNode->left = NULL;  // Nút mới sinh ra chưa có con trái
        newNode->right = NULL; // Nút mới sinh ra chưa có con phải
    }
    return newNode;
}

// (b) Hàm thêm node vào cây nhị phân tìm kiếm (BST)
// Quy tắc: Nhỏ hơn node cha thì sang trái, lớn hơn thì sang phải
struct tnode* addnode(struct tnode* root, int data) {
    // Nếu cây rỗng, node mới sẽ làm gốc (root)
    if (root == NULL) {
        return talloc(data);
    }
    
    // Nếu data nhỏ hơn giá trị node hiện tại, đệ quy thêm vào nhánh trái
    if (data < root->data) {
        root->left = addnode(root->left, data);
    } 
    // Nếu data lớn hơn giá trị node hiện tại, đệ quy thêm vào nhánh phải
    else if (data > root->data) {
        root->right = addnode(root->right, data);
    }
    // (Bỏ qua trường hợp bằng nhau vì BST thường không chứa giá trị trùng, hoặc tùy yêu cầu)
    
    return root;
}

// (c) Hàm duyệt cây theo thứ tự Tiền tố (Pre-order: Node -> Trái -> Phải)
void preorder(struct tnode* root) {
    if (root != NULL) {
        printf("%d ", root->data);   // Xử lý Node hiện tại
        preorder(root->left);        // Duyệt nhánh trái
        preorder(root->right);       // Duyệt nhánh phải
    }
}

// (d) Hàm duyệt cây theo thứ tự Trung tố (In-order: Trái -> Node -> Phải)
// Duyệt theo cách này trên BST sẽ in ra các phần tử đã được SẮP XẾP.
void inorder(struct tnode* root) {
    if (root != NULL) {
        inorder(root->left);         // Duyệt nhánh trái
        printf("%d ", root->data);   // Xử lý Node hiện tại
        inorder(root->right);        // Duyệt nhánh phải
    }
}

// (e) Hàm xóa toàn bộ cây và trả về số lượng node đã xóa
// Yêu cầu: Dùng duyệt Hậu tố (Post-order: Trái -> Phải -> Node) để xóa con trước khi xóa cha.
int deltree(struct tnode* root) {
    if (root == NULL) {
        return 0; // Nếu cây rỗng, không xóa node nào (trả về 0)
    }
    
    int count = 0;
    
    // Đệ quy xóa nhánh trái và cộng dồn số lượng
    count += deltree(root->left);
    
    // Đệ quy xóa nhánh phải và cộng dồn số lượng
    count += deltree(root->right);
    
    // Sau khi xóa hết con, tiến hành xóa node cha hiện tại
    free(root);
    
    // Trả về tổng số node đã xóa ở 2 nhánh + 1 (node hiện tại vừa free)
    return count + 1; 
}

// (f) Đoạn code test theo yêu cầu đề bài
int main() {
    struct tnode* root = NULL;
    
    // Danh sách các phần tử cần chèn theo thứ tự đề bài: 3, 1, 0, 2, 8, 6, 5, 9
    int elements[] = {3, 1, 0, 2, 8, 6, 5, 9};
    int n = sizeof(elements) / sizeof(elements[0]);
    
    printf("--- DANG CHEN CAC PHAN TU VAO CAY ---\n");
    for (int i = 0; i < n; i++) {
        root = addnode(root, elements[i]);
        printf("Da chen: %d\n", elements[i]);
    }
    
    printf("\n--- DUYET CAY TIEN TO (PRE-ORDER) ---\n");
    // Kỳ vọng: 3 1 0 2 8 6 5 9
    preorder(root);
    printf("\n");
    
    printf("\n--- DUYET CAY TRUNG TO (IN-ORDER) ---\n");
    // Kỳ vọng các số được sắp xếp tăng dần: 0 1 2 3 5 6 8 9
    inorder(root);
    printf("\n");
    
    printf("\n--- XOA CAY (DELTREE) ---\n");
    int deleted_count = deltree(root);
    root = NULL; // Reset root về NULL để tránh con trỏ rác sau khi giải phóng
    printf("Da xoa toan bo cay. Tong so node da xoa: %d\n", deleted_count);

    return 0;
}
