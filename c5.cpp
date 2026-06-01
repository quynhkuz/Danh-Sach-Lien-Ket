#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// 1. Khai bao cau truc Node Sach
struct Sach {
    char tenSach[100];
    int soLuong;
    char loaiSach; // Chi nhan 'A', 'B', 'C'
    int namXuatBan;
    struct Sach* next;
};

// Ham tao mot Node sach moi
struct Sach* taoSach(char* ten, int sl, char loai, int nam) {
    struct Sach* moi = (struct Sach*)malloc(sizeof(struct Sach));
    if (moi == NULL) {
        printf("Loi cap phat bo nho!\n");
        return NULL;
    }
    strcpy(moi->tenSach, ten);
    moi->soLuong = sl;
    moi->loaiSach = loai;
    moi->namXuatBan = nam;
    moi->next = NULL;
    return moi;
}

// Bo sung vao dau danh sach
void chenDau(struct Sach** head, struct Sach* moi) {
    if (moi == NULL) return;
    moi->next = *head;
    *head = moi;
}

// Bo sung vao cuoi danh sach
void chenCuoi(struct Sach** head, struct Sach* moi) {
    if (moi == NULL) return;

    if (*head == NULL) {
        *head = moi;
        return;
    }

    struct Sach* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = moi;
}

// Ham phu tro xoa ky tu xuong dong do fgets nhan vao
void xoaXuongDong(char* s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
}

// 2. Nhap danh sach moc noi n sach tu ban phim
void nhapDanhSach(struct Sach** head, int n) {
    for (int i = 0; i < n; i++) {
        printf("\n--- Nhap thong tin cuon sach thu %d ---\n", i + 1);

        char ten[100];
        printf("Ten sach: ");
        fgets(ten, sizeof(ten), stdin);
        xoaXuongDong(ten);

        int sl;
        printf("So luong: ");
        scanf("%d", &sl);

        char loai;
        do {
            printf("Loai sach (A, B hoac C): ");
            scanf(" %c", &loai);
            loai = toupper(loai);
        } while (loai != 'A' && loai != 'B' && loai != 'C');

        int nam;
        printf("Nam xuat ban: ");
        scanf("%d", &nam);
        getchar(); // Xoa ky tu '\n' con lai trong bo dem

        struct Sach* moi = taoSach(ten, sl, loai, nam);
        chenCuoi(head, moi);
    }
}

// 3. In danh sach moc noi ra man hinh
void inDanhSach(struct Sach* head) {
    if (head == NULL) {
        printf("Danh sach sach dang trong!\n");
        return;
    }

    printf("\n=================================================================\n");
    printf("%-25s %-12s %-13s %-15s\n",
           "Ten Sach", "So Luong", "Loai Sach", "Nam Xuat Ban");
    printf("-----------------------------------------------------------------\n");

    struct Sach* temp = head;
    while (temp != NULL) {
        printf("%-25s %-12d %-13c %-15d\n",
               temp->tenSach,
               temp->soLuong,
               temp->loaiSach,
               temp->namXuatBan);
        temp = temp->next;
    }

    printf("=================================================================\n");
}

// 4. Xoa tat ca nhung cuon sach xuat ban nam 2010
void xoaSach2010(struct Sach** head) {

    // Xu ly cac node can xoa nam ngay dau danh sach
    while (*head != NULL && (*head)->namXuatBan == 2010) {
        struct Sach* xoa = *head;
        *head = (*head)->next;
        free(xoa);
    }

    if (*head == NULL) return;

    // Xu ly cac node phia sau
    struct Sach* prev = *head;
    struct Sach* curr = (*head)->next;

    while (curr != NULL) {
        if (curr->namXuatBan == 2010) {
            prev->next = curr->next;
            free(curr);
            curr = prev->next;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

// 5. Tinh tong so cuon sach tung loai va in luon trong ham
void tinhTongTungLoai(struct Sach* head) {
    int tongA = 0, tongB = 0, tongC = 0;
    struct Sach* temp = head;

    while (temp != NULL) {
        if (temp->loaiSach == 'A')
            tongA += temp->soLuong;
        else if (temp->loaiSach == 'B')
            tongB += temp->soLuong;
        else if (temp->loaiSach == 'C')
            tongC += temp->soLuong;

        temp = temp->next;
    }

    printf("\n[KET QUA] Tong so luong sach theo tung loai:\n");
    printf(" - Loai A: %d cuon.\n", tongA);
    printf(" - Loai B: %d cuon.\n", tongB);
    printf(" - Loai C: %d cuon.\n", tongC);
}

// 6. Sap xep sach theo so luong tang dan (Interchange Sort doi gia tri)
void sapXepTangDan(struct Sach* head) {
    if (head == NULL || head->next == NULL) return;

    for (struct Sach* i = head; i->next != NULL; i = i->next) {
        for (struct Sach* j = i->next; j != NULL; j = j->next) {

            if (i->soLuong > j->soLuong) {

                // Hoan vi TenSach
                char tempTen[100];
                strcpy(tempTen, i->tenSach);
                strcpy(i->tenSach, j->tenSach);
                strcpy(j->tenSach, tempTen);

                // Hoan vi SoLuong
                int tempSl = i->soLuong;
                i->soLuong = j->soLuong;
                j->soLuong = tempSl;

                // Hoan vi LoaiSach
                char tempLoai = i->loaiSach;
                i->loaiSach = j->loaiSach;
                j->loaiSach = tempLoai;

                // Hoan vi NamXuatBan
                int tempNam = i->namXuatBan;
                i->namXuatBan = j->namXuatBan;
                j->namXuatBan = tempNam;
            }
        }
    }
}

// Giai phong bo nho dong khi ket thuc
void giaiPhongDanhSach(struct Sach** head) {
    while (*head != NULL) {
        struct Sach* temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

// 7. Ham main thuc hien kich ban bai toan
int main() {
    struct Sach* danhSachSach = NULL;
    int n;

    printf("Nhap so luong cuon sach can quan ly: ");
    scanf("%d", &n);
    getchar();

    // Nhap danh sach
    nhapDanhSach(&danhSachSach, n);

    // In danh sach ban dau
    printf("\n--> DANH SACH SACH VUA NHAP:");
    inDanhSach(danhSachSach);

    // Tinh tong so luong tung loai
    tinhTongTungLoai(danhSachSach);

    // Sap xep tang dan theo so luong
    printf("\n--> DANH SACH SACH SAU KHI SAP XEP TANG DAN THEO SO LUONG:");
    sapXepTangDan(danhSachSach);
    inDanhSach(danhSachSach);

    // Xoa sach xuat ban nam 2010
    printf("\n--> TIEN HANH XOA CAC CUON SACH XUAT BAN NAM 2010...\n");
    xoaSach2010(&danhSachSach);

    printf("--> DANH SACH SACH SAU KHI XOA:");
    inDanhSach(danhSachSach);

    // Don dep bo nho
    giaiPhongDanhSach(&danhSachSach);

    return 0;
}