#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// 1. Định nghĩa cấu trúc một Node trong danh sách liên kết đơn
struct Node {
    double heSo;
    int luyThua;
    struct Node* next;
};

typedef struct Node Node;

// Hàm tạo một Node mới và cấp phát bộ nhớ
Node* taoNode(double hs, int lt) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Loi cap phat bo nho!\n");
        exit(1);
    }
    newNode->heSo = hs;
    newNode->luyThua = lt;
    newNode->next = NULL;
    return newNode;
}

// Hàm thêm một hạng tử vào đa thức (tự động sắp xếp giảm dần theo lũy thừa)
// Sử dụng Node** head để có thể thay đổi trực tiếp con trỏ Head ở hàm main
void themHangTu(Node** head, double hs, int lt) {
    if (hs == 0) return; // Hệ số bằng 0 thì không cần thêm

    Node* newNode = taoNode(hs, lt);

    // Trường hợp danh sách rỗng hoặc lũy thừa mới lớn hơn lũy thừa của Head
    if (*head == NULL || (*head)->luyThua < lt) {
        newNode->next = *head;
        *head = newNode;
        return;
    }

    Node* curr = *head;
    Node* prev = NULL;

    // Tìm vị trí thích hợp để chèn
    while (curr != NULL && curr->luyThua > lt) {
        prev = curr;
        curr = curr->next;
    }

    // Nếu trùng lũy thừa thì cộng dồn hệ số
    if (curr != NULL && curr->luyThua == lt) {
        curr->heSo += hs;
        free(newNode); // Giải phóng node mới vì đã gộp vào node cũ
        
        // Nếu sau khi gộp hệ số bằng 0 thì xóa node này đi để tối giản đa thức
        if (curr->heSo == 0) {
            if (prev == NULL) *head = curr->next;
            else prev->next = curr->next;
            free(curr);
        }
    } else {
        // Chèn vào giữa hoặc cuối danh sách
        newNode->next = curr;
        if (prev == NULL) *head = newNode;
        else prev->next = newNode;
    }
}

// Hàm nhập đa thức từ bàn phím
void nhapDaThuc(Node** head) {
    int n;
    printf("Nhap so luong hang tu cua da thuc: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        double hs;
        int lt;
        printf("  Nhap hang tu thu %d (He so, Luy thua): ", i + 1);
        scanf("%lf %d", &hs, &lt);
        themHangTu(head, hs, lt);
    }
}

// Hàm in đa thức ra màn hình định dạng đẹp
void inDaThuc(Node* head) {
    if (head == NULL) {
        printf("0\n");
        return;
    }
    Node* curr = head;
    int isFirst = 1; // Biến đánh dấu hạng tử đầu tiên để căn chỉnh dấu + -
    while (curr != NULL) {
        if (!isFirst && curr->heSo > 0) printf(" + ");
        if (curr->heSo < 0) printf(" - ");

        double absHeSo = fabs(curr->heSo);
        if (absHeSo != 1 || curr->luyThua == 0) printf("%.2lf", absHeSo);

        if (curr->luyThua > 0) {
            printf("x");
            if (curr->luyThua > 1) printf("^%d", curr->luyThua);
        }

        isFirst = 0;
        curr = curr->next;
    }
    printf("\n");
}

// 2. Hàm tính giá trị của đa thức tại x
double tinhGiaTri(Node* head, double x) {
    double ketQua = 0;
    Node* curr = head;
    while (curr != NULL) {
        ketQua += curr->heSo * pow(x, curr->luyThua);
        curr = curr->next;
    }
    return ketQua;
}

// 3. Hàm tính đạo hàm của đa thức tại x
double tinhDaoHam(Node* head, double x) {
    double ketQua = 0;
    Node* curr = head;
    while (curr != NULL) {
        if (curr->luyThua > 0) {
            // Đạo hàm của a*x^n là a*n*x^(n-1)
            ketQua += curr->heSo * curr->luyThua * pow(x, curr->luyThua - 1);
        }
        curr = curr->next;
    }
    return ketQua;
}

// 4. Hàm tính tổng hai đa thức
Node* congDaThuc(Node* head1, Node* head2) {
    Node* headTong = NULL;
    Node* p1 = head1;
    Node* p2 = head2;

    // Duyệt qua cả 2 danh sách và tái sử dụng hàm thêm hạng tử để tự gom nhóm
    while (p1 != NULL) {
        themHangTu(&headTong, p1->heSo, p1->luyThua);
        p1 = p1->next;
    }
    while (p2 != NULL) {
        themHangTu(&headTong, p2->heSo, p2->luyThua);
        p2 = p2->next;
    }

    return headTong;
}

// Hàm giải phóng bộ nhớ của danh sách liên kết sạch sẽ
void giaiPhong(Node** head) {
    while (*head != NULL) {
        Node* temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

int main() {
    Node* daThuc1 = NULL;
    Node* daThuc2 = NULL;
    Node* daThucTong = NULL;

    printf("--- NHAP DA THUC 1 ---\n");
    nhapDaThuc(&daThuc1);
    printf("Da thuc 1: ");
    inDaThuc(daThuc1);

    // Tính giá trị và đạo hàm của đa thức 1
    double x;
    printf("\nNhap gia tri x de tinh gia tri va dao ham cua Da thuc 1: ");
    scanf("%lf", &x);
    printf("-> Gia tri cua Da thuc 1 tai x = %.2lf la: %.2lf\n", x, tinhGiaTri(daThuc1, x));
    printf("-> Gia tri dao ham cua Da thuc 1 tai x = %.2lf la: %.2lf\n", x, tinhDaoHam(daThuc1, x));

    printf("\n--- NHAP DA THUC 2 ---\n");
    nhapDaThuc(&daThuc2);
    printf("Da thuc 2: ");
    inDaThuc(daThuc2);

    // Tính tổng hai đa thức
    daThucTong = congDaThuc(daThuc1, daThuc2);
    printf("\n--- TONG HAI DA THUC ---\n");
    printf("Ket qua: ");
    inDaThuc(daThucTong);

    // Giải phóng toàn bộ bộ nhớ trước khi dừng chương trình
    giaiPhong(&daThuc1);
    giaiPhong(&daThuc2);
    giaiPhong(&daThucTong);

    return 0;
}