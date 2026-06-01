#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 1. Khai bao cau truc danh sach moc noi don cac Giang vien
typedef struct Node {
    char hoTen[50];
    char hocVi[10]; // "TS", "ThS", "CN"
    int soTietDay;
    double donGia;
    struct Node* next;
} Node;

// Ham tao 1 nut giang vien moi
Node* createNode(char* hoTen, char* hocVi, int soTietDay, double donGia) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->hoTen, hoTen);
    strcpy(newNode->hocVi, hocVi);
    newNode->soTietDay = soTietDay;
    newNode->donGia = donGia;
    newNode->next = NULL;
    return newNode;
}

// Ham bo sung vao dau danh sach (su dung con tro cap 2 de thay doi head)
void insertHead(Node** head, char* hoTen, char* hocVi, int soTietDay, double donGia) {
    Node* newNode = createNode(hoTen, hocVi, soTietDay, donGia);
    newNode->next = *head;
    *head = newNode;
}

// Ham bo sung vao cuoi danh sach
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

// Ham lay he so dua tren hoc vi
double getHeSo(char* hocVi) {
    if (strcmp(hocVi, "TS") == 0) return 1.5;
    if (strcmp(hocVi, "ThS") == 0) return 1.0;
    if (strcmp(hocVi, "CN") == 0) return 0.5;
    return 1.0; // Mac dinh
}

// Ham tinh tien giang day
double tinhTienGiangDay(Node* p) {
    return p->soTietDay * p->donGia * getHeSo(p->hocVi);
}

// 2. Nhap danh sach moc noi n giang vien tu ban phim
void inputList(Node** head, int n) {
    char hoTen[50];
    char hocVi[10];
    int soTietDay;
    double donGia;

    for (int i = 0; i < n; i++) {
        printf("\nNhap thong tin giang vien thu %d:\n", i + 1);

        printf(" - Ho va ten: ");
        scanf(" %[^\n]", hoTen);

        printf(" - Hoc vi (TS/ThS/CN): ");
        scanf("%s", hocVi);

        printf(" - So tiet day: ");
        scanf("%d", &soTietDay);

        printf(" - Don gia: ");
        scanf("%lf", &donGia);

        // Them vao cuoi danh sach
        insertTail(head, hoTen, hocVi, soTietDay, donGia);
    }
}

// 3. In danh sach moc noi ra man hinh
void printList(Node* head) {
    if (head == NULL) {
        printf("Danh sach trong.\n");
        return;
    }

    printf("---------------------------------------------------------------------------------\n");
    printf("%-25s %-12s %-15s %-15s %-18s\n",
           "Ho va ten", "Hoc vi", "So tiet day", "Don gia", "Thanh tien");
    printf("---------------------------------------------------------------------------------\n");

    Node* temp = head;
    while (temp != NULL) {
        printf("%-25s %-12s %-15d %-15.0f %-18.0f\n",
               temp->hoTen,
               temp->hocVi,
               temp->soTietDay,
               temp->donGia,
               tinhTienGiangDay(temp));
        temp = temp->next;
    }

    printf("---------------------------------------------------------------------------------\n");
}

// 4. Tim va in ra man hinh cac giang vien co hoc vi la "ThS"
void findThS(Node* head) {
    int found = 0;
    Node* temp = head;

    printf("\n--- DANH SACH GIANG VIEN CO HOC VI 'ThS' ---\n");

    while (temp != NULL) {
        if (strcmp(temp->hocVi, "ThS") == 0) {
            if (!found) {
                printf("%-25s %-15s %-15s\n",
                       "Ho va ten", "So tiet day", "Don gia");
                found = 1;
            }

            printf("%-25s %-15d %-15.0f\n",
                   temp->hoTen,
                   temp->soTietDay,
                   temp->donGia);
        }

        temp = temp->next;
    }

    if (!found) {
        printf("Khong co giang vien nao co hoc vi 'ThS'.\n");
    }
}

// 5. Sap xep cac giang vien theo so tiet day giam dan (Hoan vi du lieu)
void sortListDescending(Node* head) {
    if (head == NULL || head->next == NULL)
        return;

    for (Node* i = head; i->next != NULL; i = i->next) {
        for (Node* j = i->next; j != NULL; j = j->next) {

            if (i->soTietDay < j->soTietDay) {

                // Doi cho Ho Ten
                char tempHoTen[50];
                strcpy(tempHoTen, i->hoTen);
                strcpy(i->hoTen, j->hoTen);
                strcpy(j->hoTen, tempHoTen);

                // Doi cho Hoc Vi
                char tempHocVi[10];
                strcpy(tempHocVi, i->hocVi);
                strcpy(i->hocVi, j->hocVi);
                strcpy(j->hocVi, tempHocVi);

                // Doi cho So tiet day
                int tempSoTiet = i->soTietDay;
                i->soTietDay = j->soTietDay;
                j->soTietDay = tempSoTiet;

                // Doi cho Don gia
                double tempDonGia = i->donGia;
                i->donGia = j->donGia;
                j->donGia = tempDonGia;
            }
        }
    }
}

// Ham giai phong bo nho cua danh sach moc noi
void freeList(Node* head) {
    Node* temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Ham main dieu khien
int main() {
    Node* head = NULL;
    int n;

    printf("Nhap so luong giang vien n: ");
    scanf("%d", &n);

    // Goi ham nhap (truyen dia chi con tro head)
    inputList(&head, n);

    // In danh sach ban dau
    printf("\n--- DANH SACH GIANG VIEN VUA NHAP ---\n");
    printList(head);

    // Tim kiem giang vien ThS
    findThS(head);

    // Sap xep danh sach giam dan theo so tiet day
    printf("\n--- DANH SACH SAU KHI SAP XEP GIAM DAN THEO SO TIET DAY ---\n");
    sortListDescending(head);
    printList(head);

    // Giai phong bo nho dong truoc khi ket thuc chuong trinh
    freeList(head);

    return 0;
}