#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// 1. Dinh nghia cau truc mot Node trong danh sach lien ket don
struct Node {
    double heSo;
    int luyThua;
    struct Node* next;
};

typedef struct Node Node;

// Ham tao mot Node moi va cap phat bo nho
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

// Ham them mot hang tu vao da thuc (tu dong sap xep giam dan theo luy thua)
// Su dung Node** head de co the thay doi truc tiep con tro Head o ham main
void themHangTu(Node** head, double hs, int lt) {
    if (hs == 0) return; // He so bang 0 thi khong can them

    Node* newNode = taoNode(hs, lt);

    // Truong hop danh sach rong hoac luy thua moi lon hon luy thua cua Head
    if (*head == NULL || (*head)->luyThua < lt) {
        newNode->next = *head;
        *head = newNode;
        return;
    }

    Node* curr = *head;
    Node* prev = NULL;

    // Tim vi tri thich hop de chen
    while (curr != NULL && curr->luyThua > lt) {
        prev = curr;
        curr = curr->next;
    }

    // Neu trung luy thua thi cong don he so
    if (curr != NULL && curr->luyThua == lt) {
        curr->heSo += hs;
        free(newNode); // Giai phong node moi vi da gop vao node cu

        // Neu sau khi gop he so bang 0 thi xoa node nay di de toi gian da thuc
        if (curr->heSo == 0) {
            if (prev == NULL)
                *head = curr->next;
            else
                prev->next = curr->next;
            free(curr);
        }
    } else {
        // Chen vao giua hoac cuoi danh sach
        newNode->next = curr;
        if (prev == NULL)
            *head = newNode;
        else
            prev->next = newNode;
    }
}

// Ham nhap da thuc tu ban phim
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

// Ham in da thuc ra man hinh dinh dang dep
void inDaThuc(Node* head) {
    if (head == NULL) {
        printf("0\n");
        return;
    }

    Node* curr = head;
    int isFirst = 1; // Bien danh dau hang tu dau tien de can chinh dau + -

    while (curr != NULL) {
        if (!isFirst && curr->heSo > 0) printf(" + ");
        if (curr->heSo < 0) printf(" - ");

        double absHeSo = fabs(curr->heSo);

        if (absHeSo != 1 || curr->luyThua == 0)
            printf("%.2lf", absHeSo);

        if (curr->luyThua > 0) {
            printf("x");
            if (curr->luyThua > 1)
                printf("^%d", curr->luyThua);
        }

        isFirst = 0;
        curr = curr->next;
    }

    printf("\n");
}

// 2. Ham tinh gia tri cua da thuc tai x
double tinhGiaTri(Node* head, double x) {
    double ketQua = 0;
    Node* curr = head;

    while (curr != NULL) {
        ketQua += curr->heSo * pow(x, curr->luyThua);
        curr = curr->next;
    }

    return ketQua;
}

// 3. Ham tinh dao ham cua da thuc tai x
double tinhDaoHam(Node* head, double x) {
    double ketQua = 0;
    Node* curr = head;

    while (curr != NULL) {
        if (curr->luyThua > 0) {
            // Dao ham cua a*x^n la a*n*x^(n-1)
            ketQua += curr->heSo * curr->luyThua * pow(x, curr->luyThua - 1);
        }
        curr = curr->next;
    }

    return ketQua;
}

// 4. Ham tinh tong hai da thuc
Node* congDaThuc(Node* head1, Node* head2) {
    Node* headTong = NULL;
    Node* p1 = head1;
    Node* p2 = head2;

    // Duyet qua ca 2 danh sach va tai su dung ham them hang tu de tu gom nhom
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

// Ham giai phong bo nho cua danh sach lien ket sach se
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

    // Tinh gia tri va dao ham cua da thuc 1
    double x;

    printf("\nNhap gia tri x de tinh gia tri va dao ham cua Da thuc 1: ");
    scanf("%lf", &x);

    printf("-> Gia tri cua Da thuc 1 tai x = %.2lf la: %.2lf\n",
           x, tinhGiaTri(daThuc1, x));

    printf("-> Gia tri dao ham cua Da thuc 1 tai x = %.2lf la: %.2lf\n",
           x, tinhDaoHam(daThuc1, x));

    printf("\n--- NHAP DA THUC 2 ---\n");
    nhapDaThuc(&daThuc2);

    printf("Da thuc 2: ");
    inDaThuc(daThuc2);

    // Tinh tong hai da thuc
    daThucTong = congDaThuc(daThuc1, daThuc2);

    printf("\n--- TONG HAI DA THUC ---\n");
    printf("Ket qua: ");
    inDaThuc(daThucTong);

    // Giai phong toan bo bo nho truoc khi dung chuong trinh
    giaiPhong(&daThuc1);
    giaiPhong(&daThuc2);
    giaiPhong(&daThucTong);

    return 0;
}