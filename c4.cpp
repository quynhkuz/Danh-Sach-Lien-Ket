#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 1. Khai báo cấu trúc danh sách móc nối đơn các Giảng viên
typedef struct Node {
    char hoTen[50];
    char hocVi[10]; // "TS", "ThS", "CN"
    int soTietDay;
    double donGia;
    struct Node* next;
} Node;

// Hàm tạo 1 nút giảng viên mới
Node* createNode(char* hoTen, char* hocVi, int soTietDay, double donGia) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->hoTen, hoTen);
    strcpy(newNode->hocVi, hocVi);
    newNode->soTietDay = soTietDay;
    newNode->donGia = donGia;
    newNode->next = NULL;
    return newNode;
}

// Hàm bổ sung vào đầu danh sách (sử dụng con trỏ cấp 2 để thay đổi head)
void insertHead(Node** head, char* hoTen, char* hocVi, int soTietDay, double donGia) {
    Node* newNode = createNode(hoTen, hocVi, soTietDay, donGia);
    newNode->next = *head;
    *head = newNode;
}

// Hàm bổ sung vào cuối danh sách
void insertTail(Node** head, char* hoTen, char* hocVi, int soTietDay, double donGia) {
    Node* newNode = createNode(hoTen, hocVi, soTietDay, donGia);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// Hàm lấy hệ số dựa trên học vị
double getHeSo(char* hocVi) {
    if (strcmp(hocVi, "TS") == 0) return 1.5;
    if (strcmp(hocVi, "ThS") == 0) return 1.0;
    if (strcmp(hocVi, "CN") == 0) return 0.5;
    return 1.0; // Mặc định
}

// Hàm tính tiền giảng dạy
double tinhTienGiangDay(Node* p) {
    return p->soTietDay * p->donGia * getHeSo(p->hocVi);
}

// 2. Nhập danh sách móc nối n giảng viên từ bàn phím
void inputList(Node** head, int n) {
    char hoTen[50];
    char hocVi[10];
    int soTietDay;
    double donGia;

    for (int i = 0; i < n; i++) {
        printf("\nNhập thông tin giảng viên thứ %d:\n", i + 1);
        
        printf(" - Họ và tên: ");
        // Sử dụng " %[^\n]" để xóa khoảng trắng thừa trước đó và đọc chuỗi có dấu cách
        scanf(" %[^\n]", hoTen);
        
        printf(" - Học vị (TS/ThS/CN): ");
        scanf("%s", hocVi);
        
        printf(" - Số tiết dạy: ");
        scanf("%d", &soTietDay);
        
        printf(" - Đơn giá: ");
        scanf("%lf", &donGia);

        // Thêm vào cuối danh sách
        insertTail(head, hoTen, hocVi, soTietDay, donGia);
    }
}

// 3. In danh sách móc nối ra màn hình
void printList(Node* head) {
    if (head == NULL) {
        printf("Danh sách trống.\n");
        return;
    }
    
    printf("---------------------------------------------------------------------------------\n");
    printf("%-25s %-12s %-15s %-15s %-18s\n", "Họ và tên", "Học vị", "Số tiết dạy", "Đơn giá", "Thành tiền");
    printf("---------------------------------------------------------------------------------\n");

    Node* temp = head;
    while (temp != NULL) {
        printf("%-25s %-12s %-15d %-15.0f %-18.0f\n", 
               temp->hoTen, temp->hocVi, temp->soTietDay, temp->donGia, tinhTienGiangDay(temp));
        temp = temp->next;
    }
    printf("---------------------------------------------------------------------------------\n");
}

// 4. Tìm và in ra màn hình các giảng viên có học vị là “ThS”
void findThS(Node* head) {
    int found = 0;
    Node* temp = head;
    
    printf("\n--- DANH SÁCH GIẢNG VIÊN CÓ HỌC VỊ 'ThS' ---\n");
    while (temp != NULL) {
        if (strcmp(temp->hocVi, "ThS") == 0) {
            if (!found) {
                printf("%-25s %-15s %-15s\n", "Họ và tên", "Số tiết dạy", "Đơn giá");
                found = 1;
            }
            printf("%-25s %-15d %-15.0f\n", temp->hoTen, temp->soTietDay, temp->donGia);
        }
        temp = temp->next;
    }
    
    if (!found) {
        printf("Không có giảng viên nào có học vị 'ThS'.\n");
    }
}

// 5. Sắp xếp các giảng viên theo số tiết dạy giảm dần (Hoán vị dữ liệu)
void sortListDescending(Node* head) {
    if (head == NULL || head->next == NULL) return;

    for (Node* i = head; i->next != NULL; i = i->next) {
        for (Node* j = i->next; j != NULL; j = j->next) {
            if (i->soTietDay < j->soTietDay) {
                // Đổi chỗ Họ Tên
                char tempHoTen[50];
                strcpy(tempHoTen, i->hoTen);
                strcpy(i->hoTen, j->hoTen);
                strcpy(j->hoTen, tempHoTen);

                // Đổi chỗ Học Vị
                char tempHocVi[10];
                strcpy(tempHocVi, i->hocVi);
                strcpy(i->hocVi, j->hocVi);
                strcpy(j->hocVi, tempHocVi);

                // Đổi chỗ Số tiết dạy
                int tempSoTiet = i->soTietDay;
                i->soTietDay = j->soTietDay;
                j->soTietDay = tempSoTiet;

                // Đổi chỗ Đơn giá
                double tempDonGia = i->donGia;
                i->donGia = j->donGia;
                j->donGia = tempDonGia;
            }
        }
    }
}

// Hàm giải phóng bộ nhớ của danh sách móc nối
void freeList(Node* head) {
    Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Hàm main điều khiển
int main() {
    Node* head = NULL;
    int n;

    printf("Nhập số lượng giảng viên n: ");
    scanf("%d", &n);
    
    // Gọi hàm nhập (truyền địa chỉ con trỏ head)
    inputList(&head, n);

    // In danh sách ban đầu
    printf("\n--- DANH SÁCH GIẢNG VIÊN VỪA NHẬP ---\n");
    printList(head);

    // Tìm kiếm giảng viên ThS
    findThS(head);

    // Sắp xếp danh sách giảm dần theo số tiết dạy
    printf("\n--- DANH SÁCH SAU KHI SẮP XẾP GIẢM DẦN THEO SỐ TIẾT DẠY ---\n");
    sortListDescending(head);
    printList(head);

    // Giải phóng bộ nhớ động trước khi kết thúc chương trình
    freeList(head);

    return 0;
}